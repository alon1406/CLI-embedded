#include "sevenseg.h"
#include "main.h"

/* Bit order: G F E D C B A. A set bit turns on its segment. */
static const uint8_t digit_patterns[10] =
{
    0b0111111, 0b0000110, 0b1011011, 0b1001111, 0b1100110,
    0b1101101, 0b1111101, 0b0000111, 0b1111111, 0b1101111
};

static void SevenSeg_WritePattern(uint8_t pattern)
{
    HAL_GPIO_WritePin(SEG7_A_GPIO_Port, SEG7_A_Pin, (pattern >> 0) & 1);
    HAL_GPIO_WritePin(SEG7_B_GPIO_Port, SEG7_B_Pin, (pattern >> 1) & 1);
    HAL_GPIO_WritePin(SEG7_C_GPIO_Port, SEG7_C_Pin, (pattern >> 2) & 1);
    HAL_GPIO_WritePin(SEG7_D_GPIO_Port, SEG7_D_Pin, (pattern >> 3) & 1);
    HAL_GPIO_WritePin(SEG7_E_GPIO_Port, SEG7_E_Pin, (pattern >> 4) & 1);
    HAL_GPIO_WritePin(SEG7_F_GPIO_Port, SEG7_F_Pin, (pattern >> 5) & 1);
    HAL_GPIO_WritePin(SEG7_G_GPIO_Port, SEG7_G_Pin, (pattern >> 6) & 1);
}

void SevenSeg_ShowDigit(uint8_t digit)
{
    SevenSeg_WritePattern(digit_patterns[digit]);
}

