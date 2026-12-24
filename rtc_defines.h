//rtc_defines.h
#define FOSC             12000000
#define CCLK             (FOSC*5)
#define PCLK             (CCLK/4)


#define RTC_CLK          32768
#define PREINT_VAL       ((int) ((PCLK / RTC_CLK) - 1))
#define PREFRAC_VAL     (PCLK -((PREINT_VAL + 1) * RTC_CLK))

#define STREET_LIGHTS 24
