#include <stdint.h>
#include <stdio.h>

volatile uint8_t g_button_pressed = 0;
uint32_t g_button_press_count = 0;

// [추가] LED 상태를 추적하는 변수 (0: Off, 1: On)
uint8_t g_led_state = 0;

// =============================================================
// ITM 설정
// =============================================================
volatile uint32_t *pITM_StimulusReg = (volatile uint32_t *) 0xE0000000;
volatile uint32_t *pITM_TraceEnReg  = (volatile uint32_t *) 0xE0000E00;
volatile uint32_t *pDEMCR           = (volatile uint32_t *) 0xE000EDFC;

void ITM_SendChar(uint8_t ch)
{
    if ((*pITM_TraceEnReg & 1) && (*pDEMCR & (1 << 24)))
    {
        for (volatile int timeout = 0; timeout < 10000; timeout++)
        {
            if (*pITM_StimulusReg & 1)
            {
                *pITM_StimulusReg = ch;
                break;
            }
        }
    }
}

int _write(int file, char *ptr, int len)
{
    for (int i = 0; i < len; i++) ITM_SendChar(*ptr++);
    return len;
}

// =============================================================
// 지연 함수 (O3 대응)
// =============================================================
void software_delay(uint32_t count)
{
    // O3에서도 삭제되지 않도록 volatile 필수
    for (volatile uint32_t i = 0; i < count; i++)
    {
        __asm("NOP");
    }
}

// =============================================================
// 레지스터 주소
// =============================================================
volatile uint32_t *pClkCtrlReg        = (volatile uint32_t *)0x40023830;
volatile uint32_t *pClkCtrlRegApb2    = (volatile uint32_t *)0x40023844;

volatile uint32_t *pGPIOA_MODER       = (volatile uint32_t *)0x40020000;
volatile uint32_t *pGPIOA_ODR         = (volatile uint32_t *)0x40020014;
volatile uint32_t *pGPIOC_MODER       = (volatile uint32_t *)0x40020800;

volatile uint32_t *pSYSCFG_EXTICR4    = (volatile uint32_t *)0x40013814;
volatile uint32_t *pEXTI_IMR          = (volatile uint32_t *)0x40013C00;
volatile uint32_t *pEXTI_FTSR         = (volatile uint32_t *)0x40013C0C;
volatile uint32_t *pEXTI_PR           = (volatile uint32_t *)0x40013C14;
volatile uint32_t *pNVIC_ISER1        = (volatile uint32_t *)0xE000E104;


void EXTI15_10_IRQHandler(void)
{
    if (*pEXTI_PR & (1 << 13))
    {
        g_button_pressed = 1;
        *pEXTI_PR |= (1 << 13);
    }
}

void system_init(void)
{
    *pClkCtrlReg |= (1 << 0) | (1 << 2);
    *pClkCtrlRegApb2 |= (1 << 14);

    volatile uint32_t dummy = *pClkCtrlReg;
    (void)dummy;

    *pGPIOA_MODER &= ~(3 << 10);
    *pGPIOA_MODER |= (1 << 10);

    *pGPIOC_MODER &= ~(3 << 26);

    *pSYSCFG_EXTICR4 &= ~(0xF << 4);
    *pSYSCFG_EXTICR4 |= (0x2 << 4);

    *pEXTI_FTSR |= (1 << 13);
    *pEXTI_IMR |= (1 << 13);
    *pNVIC_ISER1 |= (1 << 8);
}

int main(void)
{
    *((volatile uint32_t *)0xE000ED88) |= (0xF << 20);

    *pDEMCR |= (1 << 24);
    *pITM_TraceEnReg |= (1 << 0);

    system_init();

    printf("System Ready (High Speed Stable).\n");

    while(1)
    {
        if (g_button_pressed)
        {
            // [수정 1] 지연 시간을 20만 -> 500만으로 대폭 증가!
            // O3 최적화에서는 CPU가 너무 빨라서 20만 번은 순식간입니다.
            software_delay(5000000);

            g_button_press_count++;

            // [수정 2] 확실한 상태 제어 (State Machine)
            // 읽고 쓰기(Read-Modify-Write) 과정에서의 오류를 방지하기 위해
            // 소프트웨어 변수(g_led_state)로 상태를 관리합니다.
            if (g_led_state == 0)
            {
                *pGPIOA_ODR |= (1 << 5); // 켜기
                g_led_state = 1;
                printf("Count: %lu (ON)\n", g_button_press_count);
            }
            else
            {
                *pGPIOA_ODR &= ~(1 << 5); // 끄기
                g_led_state = 0;
                printf("Count: %lu (OFF)\n", g_button_press_count);
            }

            g_button_pressed = 0;
        }
    }
}
