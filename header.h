//header.h
void set_external_interrup(void);
void external_ISR(void)__irq;
void external_int_occur(void);

void display_time(void);
void RTC_IntSet(void);
void RTC_ISR(void)__irq;
void set_alarm(void);
void init_alarm(unsigned int);
void init_time_set(void);

void Read_adc_time_lights(float);

u32 check_boundary(void);

