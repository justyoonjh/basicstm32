#include <stdint.h>
#include <stdio.h>

// [ITM 설정 코드 생략 없이 포함]
volatile uint32_t *pITM_StimulusReg = (volatile uint32_t *) 0xE0000000;
volatile uint32_t *pITM_TraceEnReg  = (volatile uint32_t *) 0xE0000E00;
volatile uint32_t *pDEMCR           = (volatile uint32_t *) 0xE000EDFC;

void ITM_Init(void) {
    *pDEMCR |= (1 << 24);
    *pITM_TraceEnReg |= (1 << 0);
}
void ITM_SendChar(uint8_t ch) {
    if ((*pITM_TraceEnReg & 1) && (*pDEMCR & (1 << 24))) {
        while(!(*pITM_StimulusReg & 1));
        *pITM_StimulusReg = ch;
    }
}
int _write(int file, char *ptr, int len) {
    for (int i = 0; i < len; i++) ITM_SendChar(*ptr++);
    return len;
}

int main(void)
{
    *((volatile uint32_t *)0xE000ED88) |= (0xF << 20); // FPU
    ITM_Init(); // ITM 초기화

    // 레지스터 주소
    volatile uint32_t *pClkCtrlReg  = (volatile uint32_t *)0x40023830;
    volatile uint32_t *pGPIOC_MODER = (volatile uint32_t *)0x40020800;
    volatile uint32_t *pGPIOC_IDR   = (volatile uint32_t *)0x40020810;

    // 클럭 공급 (GPIOC)
    *pClkCtrlReg |= (1 << 2);

    // 버튼 설정 (PC13 Input)
    *pGPIOC_MODER &= ~(3 << 26);

    uint32_t count = 0;

    while(1)
    {
        // 버튼 눌림 확인 (Low Active)
        if (((*pGPIOC_IDR >> 13) & 1) == 0)
        {
            // 채터링 방지 (단순 지연)
            for(volatile int i=0; i<200000; i++);

            count++;
            printf("Button Pressed: %lu\n", count);

            // 뗄 때까지 대기 (한 번만 찍히게)
            while(((*pGPIOC_IDR >> 13) & 1) == 0);
        }
    }
}
