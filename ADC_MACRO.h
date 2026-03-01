#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)
#define ADCCLK 3000000
#define CLKDIV ((PCLK/ADCCLK)-1)

#define CLK_DIV_BITS 8
#define PDN_BITS 21
#define ADC_CONV_START_BIT 24

#define D_D_B 6
#define DONE_BIT 31
#define AIN0_PIN_0_27 0x00400000
#define AIN1_PIN_0_28 0x01400000
#define AIN2_PIN_0_29 0x04400000
#define AIN3_PIN_0_30 0x10000000
