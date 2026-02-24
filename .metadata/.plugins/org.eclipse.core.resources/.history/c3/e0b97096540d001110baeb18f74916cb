#include <stdint.h>
#include <stdio.h>

// [공유 변수]
volatile uint8_t g_button_pressed = 0;
uint32_t g_button_press_count = 0;

// 함수 원형 선언
void button_init(void);

// =============================================================
// [ITM (Instrumentation Trace Macrocell) 관련 레지스터 & 함수]
// printf를 SWV 콘솔로 보내기 위한 필수 배관 공사입니다.
// =============================================================
volatile uint32_t *pITM_StimulusReg = (volatile uint32_t *) 0xE0000000; // ITM Stimulus Port 0
volatile uint32_t *pITM_TraceEnReg  = (volatile uint32_t *) 0xE0000E00; // ITM Trace Enable
volatile uint32_t *pDEMCR           = (volatile uint32_t *) 0xE000EDFC; // Debug Exception and Monitor Control

void ITM_SendChar(uint8_t ch)
{
    // 1. TRCENA 비트 켜기 (ITM 사용 활성화)
    *pDEMCR |= (1 << 24);

    // 2. Stimulus Port 0 켜기
    *pITM_TraceEnReg |= (1 << 0);

    // 3. FIFO가 비어있는지 확인 (준비될 때까지 대기)
    while(!(*pITM_StimulusReg & 1));

    // 4. 데이터 전송
    *pITM_StimulusReg = ch;
}

// printf가 내부적으로 호출하는 함수 (여기서 납치해서 ITM으로 보냄)
int _write(int file, char *ptr, int len)
{
    for (int i = 0; i < len; i++)
    {
        ITM_SendChar(*ptr++);
    }
    return len;
}


// =============================================================
// [레지스터 주소 정의] (STM32F446RE)
// =============================================================
volatile uint32_t *pEXTIMaskReg       = (uint32_t*) (0x40013C00 + 0x00);
volatile uint32_t *pEXTTIEdgeCtrlReg  = (uint32_t*) (0x40013C00 + 0x08);
volatile uint32_t *pEXTTIPendReg      = (uint32_t*) (0x40013C00 + 0x14);

volatile uint32_t *pClkCtrlReg        = (uint32_t*) (0x40023800 + 0x30);
volatile uint32_t *pClkCtrlRegApb2    = (uint32_t*) (0x40023800 + 0x44);

volatile uint32_t *pGPIOAModeReg      = (uint32_t*) (0x40020000 + 0x00);

volatile uint32_t *pNVICIRQEnReg      = (uint32_t*) 0xE000E100;


int main(void)
{
    // [안전장치] FPU 활성화
    *((volatile uint32_t *)0xE000ED88) |= (0xF << 20);

    button_init();

    while(1)
    {
        // 동시 접근 방지 (Atomic Access)
        *pEXTIMaskReg &= ~(1 << 0);

        if(g_button_pressed) {
            // 채터링 방지 지연
            for(volatile uint32_t i = 0; i < 500000/2; i++);

            g_button_press_count++;

            // 이제 이 printf는 위에서 만든 _write -> ITM_SendChar를 통해 나갑니다!
            printf("Button is pressed : %lu\n", g_button_press_count);

            g_button_pressed = 0;
        }

        *pEXTIMaskReg |= (1 << 0);
    }
}


void button_init(void)
{
    *pClkCtrlReg |= (1 << 0);
    *pClkCtrlRegApb2 |= (1 << 14);

    *pGPIOAModeReg &= ~(3 << 0); // PA0 Input

    *pEXTTIEdgeCtrlReg |= (1 << 0); // Rising Edge

    *pEXTIMaskReg |= (1 << 0); // Unmask

    *pNVICIRQEnReg |= (1 << 6); // Enable IRQ #6
}

void EXTI0_IRQHandler(void)
{
    g_button_pressed = 1;
    *pEXTTIPendReg |= (1 << 0); // Clear Pending Flag
}
