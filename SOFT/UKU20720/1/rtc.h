#define SEC_IN_DAY 		86400
#define DAY_IN_RTC		BKP_DATA_1
#define MONTH_IN_RTC	BKP_DATA_2
#define YEAR_IN_RTC		BKP_DATA_3

#ifndef __RTC_H
#define __RTC_H

#include "gd32f20x.h"
#include <stdio.h>

void nvic_configuration(void);
void rtc_configuration(void);
uint32_t time_regulate(void);
void time_adjust(void);
void time_display(uint32_t timevar);
void time_show(void);
uint8_t usart_scanf(uint32_t value);
void calendar_hndl(void);
void time_hndl(void);

#endif /* __RTC_H */

