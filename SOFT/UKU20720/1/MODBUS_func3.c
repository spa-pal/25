#include "MODBUS_func3.h"
#include "eeprom_map.h"
#include "main.h"
#include "MODBUS_RTU.h"
//#include <LPC17xx.H>
#include "snmp_data_file.h"
#include "25lc640.h"

signed short UB20_minus_DU;
char sntp_ip1_mb, sntp_ip2_mb, sntp_ip3_mb, sntp_ip4_mb;
char numbat_mb;
unsigned char sk_sign_0_mb, sk_zvuk_en_0_mb, sk_lcd_en_0_mb;
unsigned char sk_sign_1_mb, sk_zvuk_en_1_mb, sk_lcd_en_1_mb;
unsigned char sk_sign_2_mb, sk_zvuk_en_2_mb, sk_lcd_en_2_mb;
unsigned char sk_sign_3_mb, sk_zvuk_en_3_mb, sk_lcd_en_3_mb;
unsigned short tventmax_mb; 

void wr_reg_func3(void){ //Заполнение регистров для функции 3 перед их отправкой
	UB20_minus_DU=UB20-DU;
	
	//считать данные, если их запрашивают. Почему то нет в ОЗУ этих регистров
		sntp_ip1_mb=(char)(lc640_read_int(EE_SNTP_IP1));
		sntp_ip2_mb=(char)(lc640_read_int(EE_SNTP_IP2));
		sntp_ip3_mb=(char)(lc640_read_int(EE_SNTP_IP3));
		sntp_ip4_mb=(char)(lc640_read_int(EE_SNTP_IP4));

	numbat_mb=(char)(NUMBAT);
	if(SK_SIGN[0]) sk_sign_0_mb=0; else sk_sign_0_mb=1;
	if(SK_ZVUK_EN[0]) sk_zvuk_en_0_mb=0;  else sk_zvuk_en_0_mb=1;
	if(SK_LCD_EN[0]) sk_lcd_en_0_mb=0; else sk_lcd_en_0_mb=1;
	if(SK_SIGN[1]) sk_sign_1_mb=0; else sk_sign_1_mb=1;
	if(SK_ZVUK_EN[1]) sk_zvuk_en_1_mb=0;  else sk_zvuk_en_1_mb=1;
	if(SK_LCD_EN[1]) sk_lcd_en_1_mb=0; else sk_lcd_en_1_mb=1;
	if(SK_SIGN[2]) sk_sign_2_mb=0; else sk_sign_2_mb=1;
	if(SK_ZVUK_EN[2]) sk_zvuk_en_2_mb=0;  else sk_zvuk_en_2_mb=1;
	if(SK_LCD_EN[2]) sk_lcd_en_2_mb=0; else sk_lcd_en_2_mb=1;
	if(SK_SIGN[3]) sk_sign_3_mb=0; else sk_sign_3_mb=1;
	if(SK_ZVUK_EN[3]) sk_zvuk_en_3_mb=0;  else sk_zvuk_en_3_mb=1;
	if(SK_LCD_EN[3]) sk_lcd_en_3_mb=0; else sk_lcd_en_3_mb=1;
	tventmax_mb=TVENTMAX*10;					 
}
//----------- Таблица адресов функц 3
//адреса распологаются по порядку, если нет регистра, то &NULL_0, &NULL_0,
unsigned char *const reg_func3 []={
&NULL_0,  //0
&NULL_0,  //0
&NULL_0,  //1
&NULL_0,  //1
&NULL_0,  //2
&NULL_0,  //2
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0, //10
&NULL_0, //10

(unsigned char*)&RTC_YEAR+1,		//Рег11  Время, год
(unsigned char*)&RTC_YEAR,  		//Рег11  Время, год
(unsigned char*)&RTC_MONTH+1,		//Рег12  Время, месяц
(unsigned char*)&RTC_MONTH,  		//Рег12  Время, месяц
(unsigned char*)&RTC_DAY+1,		//Рег13  Время, день месяца
(unsigned char*)&RTC_DAY,  		//Рег13  Время, день месяца
(unsigned char*)&RTC_HOUR+1,		//Рег14  Время, час
(unsigned char*)&RTC_HOUR,  		//Рег14  Время, час
(unsigned char*)&RTC_MIN+1,		//Рег15  Время, минуты
(unsigned char*)&RTC_MIN,  		//Рег15  Время, минутыы	
(unsigned char*)&RTC_SEC+1,		//Рег16  Время, секунды
(unsigned char*)&RTC_SEC,  		//Рег16  Время, секунды
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
(unsigned char*)&NUMIST+1,	//Рег20  Количество выпрямителей в структуре
(unsigned char*)&NUMIST,  	//Рег20  Количество выпрямителей в структуре
(unsigned char*)&PAR+1,		//Рег21  Параллельная работа выпрямителей вкл./выкл.
(unsigned char*)&PAR,		//Рег21  Параллельная работа выпрямителей вкл./выкл.
(unsigned char*)&ZV_ON+1,	//Рег22  Звуковая аварийная сигнализация вкл./выкл.
(unsigned char*)&ZV_ON,		//Рег22  Звуковая аварийная сигнализация вкл./выкл.
&NULL_0,
&NULL_0,
(unsigned char*)&UBM_AV+1,	//Рег24  Аварийный уровень отклонения напряжения средней точки батареи, %
(unsigned char*)&UBM_AV,	//Рег24  Аварийный уровень отклонения напряжения средней точки батареи, %
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
(unsigned char*)&TBAT+1,	//Рег30  Период проверки цепи батареи, минут.
(unsigned char*)&TBAT,		//Рег30  Период проверки цепи батареи, минут.
(unsigned char*)&UMAX+1,	//Рег31  Максимальное (аварийное) напряжение выпрямителей, 0.1В
(unsigned char*)&UMAX,		//Рег31  Максимальное (аварийное) напряжение выпрямителей, 0.1В
(unsigned char*)&UB20_minus_DU+1,	//Рег32  Минимальное (аварийное) напряжение выпрямителей, 0.1В
(unsigned char*)&UB20_minus_DU,	   //Рег32  Минимальное (аварийное) напряжение выпрямителей, 0.1В
(unsigned char*)&UB0+1,		//Рег33  Напряжение содержания батареи при 0гЦ, 0.1В
(unsigned char*)&UB0,		//Рег33  Напряжение содержания батареи при 0гЦ, 0.1В
(unsigned char*)&UB20+1,		//Рег34  Напряжение содержания батареи при 20гЦ, 0.1В
(unsigned char*)&UB20,			//Рег34  Напряжение содержания батареи при 20гЦ, 0.1В
(unsigned char*)&USIGN+1,		//Рег35  Минимальное (сигнальное) напряжение батареи, 1В
(unsigned char*)&USIGN,			//Рег35  Минимальное (сигнальное) напряжение батареи, 1В
(unsigned char*)&UMN+1,		//Рег36  Минимальное (аварийное) напряжение питающей сети, 1В
(unsigned char*)&UMN,		//Рег36  Минимальное (аварийное) напряжение питающей сети, 1В
(unsigned char*)&U0B+1,		//Рег37  Рабочее напряжение при невведенных батареях, 0.1В
(unsigned char*)&U0B,		//Рег37  Рабочее напряжение при невведенных батареях, 0.1В
(unsigned char*)&IKB+1,		//Рег38  Ток контроля наличия батареи, 0.1а
(unsigned char*)&IKB,		//Рег38  Ток контроля наличия батареи, 0.1а
(unsigned char*)&IZMAX+1,	//Рег39  Ток заряда батареи максимальный, 0.1А
(unsigned char*)&IZMAX,		//Рег39  Ток заряда батареи максимальный, 0.1А
(unsigned char*)&IMAX+1,	//Рег40  Ток переключения на большее кол-во выпрямителей, 0.1А
(unsigned char*)&IMAX,		//Рег40  Ток переключения на большее кол-во выпрямителей, 0.1А
(unsigned char*)&IMIN+1,	//Рег41  Ток переключения на меньшее кол-во выпрямителей, 0.1А
(unsigned char*)&IMIN,		//Рег41  Ток переключения на меньшее кол-во выпрямителей, 0.1А
(unsigned char*)&UVZ+1,		//Рег42  Напряжение выравнивающего заряда, 0.1В
(unsigned char*)&UVZ,		//Рег42  Напряжение выравнивающего заряда, 0.1В
(unsigned char*)&TZAS+1,	//Рег43  Время задержки включения выпрямителей, сек
(unsigned char*)&TZAS,		//Рег43  Время задержки включения выпрямителей, сек
(unsigned char*)&TMAX+1,	//Рег44  Температура выпрямителей аварийная, 1гЦ
(unsigned char*)&TMAX,	   	//Рег44  Температура выпрямителей аварийная, 1гЦ
(unsigned char*)&TSIGN+1,	//Рег45  Температура выпрямителей сигнальная, 1гЦ
(unsigned char*)&TSIGN,		//Рег45  Температура выпрямителей сигнальная, 1гЦ
(unsigned char*)&TBATMAX+1,	//Рег46  Температура батареи аварийная, 1гЦ
(unsigned char*)&TBATMAX,	//Рег46  Температура батареи аварийная, 1гЦ
(unsigned char*)&TBATSIGN+1,	//Рег47  Температура батареи сигнальная, 1гЦ
(unsigned char*)&TBATSIGN,		//Рег47  Температура батареи сигнальная, 1гЦ
(unsigned char*)&speedChrgCurr+1,//Рег48  Ток ускоренного заряда, 0.1А	
(unsigned char*)&speedChrgCurr,	 //Рег48  Ток ускоренного заряда, 0.1А
(unsigned char*)&speedChrgVolt+1,	//Рег49	 Напряжение ускоренного заряда, 0.1В	
(unsigned char*)&speedChrgVolt,		//Рег49	 Напряжение ускоренного заряда, 0.1В
(unsigned char*)&speedChrgTimeInHour+1,	 //Рег50	 Время ускоренного заряда, 1ч
(unsigned char*)&speedChrgTimeInHour,	 //Рег50	 Время ускоренного заряда, 1ч
(unsigned char*)&U_OUT_KONTR_MAX+1,		//Рег51	 Контроль выходного напряжения, Umax, 0.1В
(unsigned char*)&U_OUT_KONTR_MAX,		//Рег51	 Контроль выходного напряжения, Umax, 0.1В
(unsigned char*)&U_OUT_KONTR_MIN+1,	   	//Рег52	 Контроль выходного напряжения, Umin, 0.1В
(unsigned char*)&U_OUT_KONTR_MIN,	   	//Рег52	 Контроль выходного напряжения, Umin, 0.1В
(unsigned char*)&U_OUT_KONTR_DELAY+1,	//Рег53	 Контроль выходного напряжения, Tзадержки, 1сек.
(unsigned char*)&U_OUT_KONTR_DELAY,		//Рег53	 Контроль выходного напряжения, Tзадержки, 1сек.
(unsigned char*)&UB0+1,	   //Рег54	 Установка выходного напряжения для ИПС без батареи(СГЕП-ГАЗПРОМ)
(unsigned char*)&UB0,	   //Рег54	 Установка выходного напряжения для ИПС без батареи(СГЕП-ГАЗПРОМ)
(unsigned char*)&UMAXN+1,	//Рег55  Максимальное (аварийное) напряжение питающей сети, 1В	
(unsigned char*)&UMAXN,	   	//Рег55  Максимальное (аварийное) напряжение питающей сети, 1В
(unsigned char*)&SNTP_ENABLE+1,	   //Рег56  период синхронизации времени, 0-выкл, 1-1ч, 2-1сут., 3-1-нед.
(unsigned char*)&SNTP_ENABLE,	   //Рег56  период синхронизации времени, 0-выкл, 1-1ч, 2-1сут., 3-1-нед.
(unsigned char*)&SNTP_GMT+1,	   //Рег57  Часовой пояс, от -12 до +13
(unsigned char*)&SNTP_GMT,		   //Рег57  Часовой пояс, от -12 до +13
&NULL_0,	
(unsigned char*)&sntp_ip1_mb,	  //Рег58  1 число IP
&NULL_0,	
(unsigned char*)&sntp_ip2_mb,	  //Рег59  2 число IP
&NULL_0,	
(unsigned char*)&sntp_ip3_mb,	  //Рег60  3 число IP
&NULL_0,	
(unsigned char*)&sntp_ip4_mb,	  //Рег61  4 число IP
&NULL_0,	
(unsigned char*)&numbat_mb,		 //Рег62  количество АКБ
&NULL_0,	
(unsigned char*)&NUMDT,			 //Рег63  количество датчиков температуры
&NULL_0,	
(unsigned char*)&NUMMAKB,		//Рег64  количество мониторов АКБ 0,2,4
&NULL_0,	
(unsigned char*)&NUMSK,			//Рег65  количество СК
&NULL_0,	
(unsigned char*)&num_rki,	   //Рег66  количество РКИ
&NULL_0,	
(unsigned char*)&num_net_in,	  //Рег67  количество сетевых вводов
&NULL_0,	
(unsigned char*)&NUMBDR,		//Рег68  количество доп. реле
&NULL_0,	
(unsigned char*)&NUMENMV,		//Рег69  количество ЭНМВ
(unsigned char*)&BAT_C_POINT_NUM_ELEM+1,//Рег70  количество 2В элементов АКБ  0-200	
(unsigned char*)&BAT_C_POINT_NUM_ELEM,	//Рег70  количество 2В элементов АКБ  0-200
(unsigned char*)&BAT_C_POINT_20+1,		//Рег71  уставка С20   0,1А*ч	10-25000
(unsigned char*)&BAT_C_POINT_20,	   //Рег71  уставка С20   0,1А*ч	10-25000
(unsigned char*)&BAT_C_POINT_10+1,	   //Рег72  уставка С10   0,1А*ч	10-21000
(unsigned char*)&BAT_C_POINT_10,	   //Рег72  уставка С10   0,1А*ч	10-21000
(unsigned char*)&BAT_C_POINT_5+1,	   //Рег73  уставка С5	   0,1А*ч	10-20000
(unsigned char*)&BAT_C_POINT_5,		  //Рег73  уставка С5	   0,1А*ч	10-20000
(unsigned char*)&BAT_C_POINT_3+1,	 //Рег74  уставка С3	   0,1А*ч	10-18000
(unsigned char*)&BAT_C_POINT_3,		 //Рег74  уставка С3	   0,1А*ч	10-18000
(unsigned char*)&BAT_C_POINT_1+1,	 //Рег75  уставка С1	   0,1А*ч	10-16000
(unsigned char*)&BAT_C_POINT_1,		//Рег75  уставка С1	   0,1А*ч	10-16000
(unsigned char*)&BAT_C_POINT_1_2+1,	//Рег76  уставка С1/2    0,1А*ч	   10-13000
(unsigned char*)&BAT_C_POINT_1_2,	//Рег76  уставка С1/2    0,1А*ч	   10-13000
(unsigned char*)&BAT_C_POINT_1_6+1,	//Рег77  уставка С1/6    0,1А*ч	   10-8000
(unsigned char*)&BAT_C_POINT_1_6,	//Рег77  уставка С1/6    0,1А*ч	   10-8000
(unsigned char*)&BAT_U_END_20+1,	//Рег78  уставка U20   0,1В	 1.0-1000.0
(unsigned char*)&BAT_U_END_20,		//Рег78  уставка U20   0,1В	 1.0-1000.0
(unsigned char*)&BAT_U_END_10+1,	//Рег79  уставка U10   0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_10,	   //Рег79  уставка U10   0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_5+1,	   //Рег80  уставка U5	  0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_5,	   //Рег80  уставка U5	  0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_3+1,	  //Рег81  уставка U3	  0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_3,	  //Рег81  уставка U3	  0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_1+1,	  //Рег82  уставка U1	  0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_1,	  //Рег82  уставка U1	  0,1В	  1.0-1000.0
(unsigned char*)&BAT_U_END_1_2+1, //Рег83  уставка U1/2   0,1В  1.0-1000.0	
(unsigned char*)&BAT_U_END_1_2,	  //Рег83  уставка U1/2   0,1В  1.0-1000.0
(unsigned char*)&BAT_U_END_1_6+1, //Рег84  уставка U1/6  0,1В	  1.0-1000.0	
(unsigned char*)&BAT_U_END_1_6,	  //Рег84  уставка U1/6  0,1В	  1.0-1000.0
(unsigned char*)&BAT_K_OLD+1,	  //Рег85  коэффициент старения АКБ , 0,01, макс=1,00 min=0.10
(unsigned char*)&BAT_K_OLD,		  //Рег85  коэффициент старения АКБ , 0,01, макс=1,00 min=0.10
(unsigned char*)&UVENTOFF+1,	  //Рег86  Uоткл. вентилятора АКБ, 1В	 15-250
(unsigned char*)&UVENTOFF,		  //Рег86  Uоткл. вентилятора АКБ, 1В	 15-250
(unsigned char*)&IMAX_VZ+1,		  //Рег87  макс. ток выравн. заряда , 0,1А   10-2000
(unsigned char*)&IMAX_VZ,		  //Рег87  макс. ток выравн. заряда , 0,1А   10-2000
(unsigned char*)&VZ_HR+1,		 //Рег88  время выравн. заряда, если =0,  то 0,5 часа. max=72ч, 1ч
(unsigned char*)&VZ_HR,			 //Рег88  время выравн. заряда, если =0,  то 0,5 часа. max=72ч, 1ч
&NULL_0,	
(unsigned char*)&VZ_CH_VENT_BLOK, //Рег89  блокирование ВЗ вентиляцией СК1, 1-вкл
&NULL_0,	
(unsigned char*)&speedChrgAvtEn,  //Рег90  автом. УЗ, 1-вкл
(unsigned char*)&speedChrgDU+1,	  //Рег91  dU УЗ, 1В	  1-100
(unsigned char*)&speedChrgDU,	  //Рег91  dU УЗ, 1В	  1-100
&NULL_0,
(unsigned char*)&speedChrgBlckSrc,//Рег92  блокирование УЗ  0-выкл, 2-CK2
&NULL_0,
(unsigned char*)&speedChrgBlckLog,//Рег93  сигнал блокирование УЗ  1-замкн, 0-разомкн.
&NULL_0,	
(unsigned char*)&SP_CH_VENT_BLOK, //Рег94  блокирование УЗ вентиляцией СК1 1-вкл, 0-выкл.
(unsigned char*)&UZ_U+1,	  //Рег95  Напряжение уравнительного заряда, 0,1В	  Uб20*10-2600
(unsigned char*)&UZ_U,		  //Рег95  Напряжение уравнительного заряда, 0,1В	  Uб20*10-2600
(unsigned char*)&UZ_IMAX+1,	  //Рег96  Ток уравнительного заряда, 0,1А  10-10000
(unsigned char*)&UZ_IMAX,	  //Рег96  Ток уравнительного заряда, 0,1А  10-10000
(unsigned char*)&UZ_T+1,	 //Рег97  Время работы уравнительного заряда, 1ч	 1-72
(unsigned char*)&UZ_T,		 //Рег97  Время работы уравнительного заряда, 1ч	 1-72
(unsigned char*)&FZ_U1+1,	 //Рег98  Напряжение формовочного заряда 1, 0,1В	  Uб20*10-3000
(unsigned char*)&FZ_U1,		 //Рег98  Напряжение формовочного заряда 1, 0,1В	  Uб20*10-3000
(unsigned char*)&FZ_IMAX1+1, //Рег99  Ток формовочного заряда 1, 0,1А   10-1000	
(unsigned char*)&FZ_IMAX1,	 //Рег99  Ток формовочного заряда 1, 0,1А   10-1000
&NULL_0,	 // здесь 2 регистра для выравнивания токов
&NULL_0,
&NULL_0,
&NULL_0,
(unsigned char*)&FZ_T1+1,//Рег102  Время работы формовочного заряда 1, 1ч 1-10	
(unsigned char*)&FZ_T1,	 //Рег102  Время работы формовочного заряда 1, 1ч 1-10
(unsigned char*)&FZ_ISW12+1, //Рег103  Ток переключения ФЗ, 0,1А	  10-1000	
(unsigned char*)&FZ_ISW12,	 //Рег103  Ток переключения ФЗ, 0,1А	  10-1000
(unsigned char*)&FZ_U2+1,	 //Рег104  Напряжение формовочного заряда 2, 0,1В   Uб20*10-3000
(unsigned char*)&FZ_U2,		 //Рег104  Напряжение формовочного заряда 2, 0,1В   Uб20*10-3000
(unsigned char*)&FZ_IMAX2+1, //Рег105  Ток формовочного заряда 2, 0,1А	10-1000	
(unsigned char*)&FZ_IMAX2,	 //Рег105  Ток формовочного заряда 2, 0,1А	10-1000
(unsigned char*)&FZ_T2+1,	 //Рег106  Время работы формовочного заряда 2, 1ч  1-10
(unsigned char*)&FZ_T2,		 //Рег106  Время работы формовочного заряда 2, 1ч  1-10
&NULL_0,					 //Рег107  отключение аварийного сигнала 0-ручн., 1-автом.
(unsigned char*)&AV_OFF_AVT, //Рег107  отключение аварийного сигнала 0-ручн., 1-автом.
&NULL_0,	
(unsigned char*)&APV_ON1,	//Рег108  АПВ 1й уровень 0-выкл., 1-вкл.
&NULL_0,	
(unsigned char*)&APV_ON2,  //Рег109  АПВ 2й уровень 0-выкл., 1-вкл.
&NULL_0,	
(unsigned char*)&APV_ON2_TIME,//Рег110  АПВ 2й уровень период, 1ч , 1-24ч
&NULL_0,	
(unsigned char*)&sk_sign_0_mb,//Рег111  СК1 авария: 1-замкнун, 0-разомкнут
&NULL_0,	
(unsigned char*)&sk_zvuk_en_0_mb,  //Рег112  СК1 авария звук: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&sk_lcd_en_0_mb, //Рег113  СК1 авария ЛСД: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&sk_sign_1_mb,//Рег114  СК2 авария: 1-замкнун, 0-разомкнут
&NULL_0,	
(unsigned char*)&sk_zvuk_en_1_mb,  //Рег115  СК2 авария звук: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&sk_lcd_en_1_mb, //Рег116  СК2 авария ЛСД: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&sk_sign_2_mb,//Рег117  СК3 авария: 1-замкнун, 0-разомкнут
&NULL_0,	
(unsigned char*)&sk_zvuk_en_2_mb,  //Рег118  СК3 авария звук: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&sk_lcd_en_2_mb, //Рег119  СК3 авария ЛСД: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&sk_sign_3_mb,//Рег120  СК4 авария: 1-замкнун, 0-разомкнут
&NULL_0,	
(unsigned char*)&sk_zvuk_en_3_mb,  //Рег121  СК4 авария звук: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&sk_lcd_en_3_mb, //Рег122  СК4 авария ЛСД: 0-выкл, 1-вкл
&NULL_0,	
(unsigned char*)&TERMOKOMPENS, //Рег123  термокомпенсация 0-выкл, 1-вкл
(unsigned char*)&FORVARDBPSCHHOUR+1,//Рег124  Время ротации БПС, 1ч, 0-500ч, 0-выкл	
(unsigned char*)&FORVARDBPSCHHOUR,	//Рег124  Время ротации БПС, 1ч, 0-500ч, 0-выкл
&NULL_0,	
(unsigned char*)&DOP_RELE_FUNC,	//Рег125  назначение доп реле 0-УЗ или ВЗ, 1-разряж.АКБ
&NULL_0,	
(unsigned char*)&ipsBlckSrc, //Рег126  блокировка ИПС, 0-выкл, 1-СК1, 2-СК2
&NULL_0,	
(unsigned char*)&ipsBlckLog, //Рег127  сигнал блокирования, 0-разомкн. 1-замкн.
&NULL_0,	
(unsigned char*)&MODBUS_ADRESS,	//Рег128  адрес модбас	1-254
(unsigned char*)&MODBUS_BAUDRATE+1,	  //Рег129  скорость/10
(unsigned char*)&MODBUS_BAUDRATE,	  //Рег129  скорость/10
&NULL_0,	
(unsigned char*)&ETH_IS_ON,	  //Рег130  интернет, 0-вкл. 1-выкл
&NULL_0,	
(unsigned char*)&ETH_DHCP_ON,//Рег131  интернет DHCP, 0-вкл. 1-выкл.	
&NULL_0,	
(unsigned char*)&ETH_IP_1, //Рег132  интернет IP число 1
&NULL_0,	
(unsigned char*)&ETH_IP_2, //Рег133  интернет IP число 2
&NULL_0,	
(unsigned char*)&ETH_IP_3, //Рег134  интернет IP число 3
&NULL_0,	
(unsigned char*)&ETH_IP_4, //Рег135  интернет IP число 4
&NULL_0,	
(unsigned char*)&ETH_MASK_1, //Рег136  маска сети число 1
&NULL_0,	
(unsigned char*)&ETH_MASK_2, //Рег137  маска сети число 2
&NULL_0,	
(unsigned char*)&ETH_MASK_3, //Рег138  маска сети число 3
&NULL_0,	
(unsigned char*)&ETH_MASK_4, //Рег139  маска сети число 4
&NULL_0,	
(unsigned char*)&ETH_GW_1,	//Рег140  шлюз число 1
&NULL_0,	
(unsigned char*)&ETH_GW_2,	//Рег141  шлюз число 2
&NULL_0,	
(unsigned char*)&ETH_GW_3,	//Рег142  шлюз число 3
&NULL_0,	
(unsigned char*)&ETH_GW_4,	//Рег143  шлюз число 4
(unsigned char*)&ETH_SNMP_PORT_READ+1,	//Рег144  порт чтения
(unsigned char*)&ETH_SNMP_PORT_READ,	//Рег144  порт чтения
(unsigned char*)&ETH_SNMP_PORT_WRITE+1,	//Рег145  порт записи
(unsigned char*)&ETH_SNMP_PORT_WRITE,	//Рег145  порт записи
&NULL_0,	
(unsigned char*)&snmp_community[0], //Рег146  пароль знак 1
&NULL_0,	
(unsigned char*)&snmp_community[1], //Рег147  пароль знак 2
&NULL_0,	
(unsigned char*)&snmp_community[2], //Рег148  пароль знак 3
&NULL_0,	
(unsigned char*)&snmp_community[3], //Рег149  пароль знак 4
&NULL_0,	
(unsigned char*)&snmp_community[4], //Рег150  пароль знак 5
&NULL_0,	
(unsigned char*)&snmp_community[5], //Рег151  пароль знак 6
&NULL_0,	
(unsigned char*)&snmp_community[6], //Рег152  пароль знак 7
&NULL_0,	
(unsigned char*)&snmp_community[7], //Рег153  пароль знак 8
&NULL_0,	
(unsigned char*)&ETH_TRAP1_IP_1,   //Рег154  TRAP1 IP число 1
&NULL_0,	
(unsigned char*)&ETH_TRAP1_IP_2,   //Рег155  TRAP1 IP число 2
&NULL_0,	
(unsigned char*)&ETH_TRAP1_IP_3,   //Рег156  TRAP1 IP число 3
&NULL_0,	
(unsigned char*)&ETH_TRAP1_IP_4,   //Рег157  TRAP1 IP число 4

&NULL_0,	
(unsigned char*)&ETH_TRAP2_IP_1,   //Рег158  TRAP2 IP число 1
&NULL_0,	
(unsigned char*)&ETH_TRAP2_IP_2,   //Рег159  TRAP2 IP число 2
&NULL_0,	
(unsigned char*)&ETH_TRAP2_IP_3,   //Рег160  TRAP2 IP число 3
&NULL_0,	
(unsigned char*)&ETH_TRAP2_IP_4,   //Рег161  TRAP2 IP число 4
&NULL_0,	
(unsigned char*)&ETH_TRAP3_IP_1,   //Рег162  TRAP3 IP число 1
&NULL_0,	
(unsigned char*)&ETH_TRAP3_IP_2,   //Рег163  TRAP3 IP число 2
&NULL_0,	
(unsigned char*)&ETH_TRAP3_IP_3,   //Рег164  TRAP3 IP число 3
&NULL_0,	
(unsigned char*)&ETH_TRAP3_IP_4,   //Рег165  TRAP3 IP число 4
&NULL_0,	
(unsigned char*)&ETH_TRAP4_IP_1,   //Рег166  TRAP4 IP число 1
&NULL_0,	
(unsigned char*)&ETH_TRAP4_IP_2,   //Рег167  TRAP4 IP число 2
&NULL_0,	
(unsigned char*)&ETH_TRAP4_IP_3,   //Рег168  TRAP4 IP число 3
&NULL_0,	
(unsigned char*)&ETH_TRAP4_IP_4,   //Рег169  TRAP4 IP число 4
&NULL_0,	
(unsigned char*)&ETH_TRAP5_IP_1,   //Рег170  TRAP5 IP число 1
&NULL_0,	
(unsigned char*)&ETH_TRAP5_IP_2,   //Рег171  TRAP5 IP число 2
&NULL_0,	
(unsigned char*)&ETH_TRAP5_IP_3,   //Рег172  TRAP5 IP число 3
&NULL_0,	
(unsigned char*)&ETH_TRAP5_IP_4,   //Рег173  TRAP5 IP число 4
&NULL_0,	
(unsigned char*)&snmp_web_passw[0],//Рег174  пароль знак 1
&NULL_0,	
(unsigned char*)&snmp_web_passw[1],//Рег175  пароль знак 2
&NULL_0,	
(unsigned char*)&snmp_web_passw[2],//Рег176  пароль знак 3
&NULL_0,							//Рег177  перезагрузка УКУ
&NULL_0,							//Рег177  перезагрузка УКУ
(unsigned char*)&tventmax_mb+1,	   //Рег178  порог ресурса вентилятора
(unsigned char*)&tventmax_mb,	   //Рег178  порог ресурса вентилятора
&NULL_0,	
(unsigned char*)&ICA_EN,		  //Рег179  выравн.токов, 0-ведомый, 1-включено, 2-внешн.упр.
&NULL_0,	
(unsigned char*)&ICA_CH,		 //Рег180  выравн.токов, 0-MODBUS-RTU, 1-MODBUS-TCP, 2-RS485-2
&NULL_0,	
(unsigned char*)&ICA_MODBUS_TCP_IP1,  //Рег181  IP ведомого число 1
&NULL_0,	
(unsigned char*)&ICA_MODBUS_TCP_IP2,  //Рег182  IP ведомого число 2
&NULL_0,	
(unsigned char*)&ICA_MODBUS_TCP_IP3,  //Рег183  IP ведомого число 3
&NULL_0,	
(unsigned char*)&ICA_MODBUS_TCP_IP4,  //Рег184  IP ведомого число 4
&NULL_0,	
(unsigned char*)&ICA_MODBUS_TCP_UNIT_ID, //Рег185  адрес ведомого MODBUS-TCP	 1-254
&NULL_0,	
(unsigned char*)&ICA_MODBUS_ADDRESS,	//Рег186  адрес ведомого  MODBUS-RTU  1-254
&NULL_0,	
(unsigned char*)&PWM_START,			  //Рег187  стартовый ШИМ, 1%, 10-100%
&NULL_0,	
(unsigned char*)&KB_ALGORITM,		//Рег188  проверка цепи АКБ, 1-1ступень, 2-2, 3-3
&NULL_0,	
(unsigned char*)&REG_SPEED,	  //Рег189  скорость регулирования, 1-стандарт, 2-с/2, 3-с/3, 4-c/4, 5-c/5
&NULL_0,	
(unsigned char*)&SMART_SPC,	 //Рег190  спецзаряды, 0-запрещены, 1-разрешены
//для ИБЭП
&NULL_0,	
(unsigned char*)&NUMPHASE,	//Рег191  фазность сети, 1-1ф, 3-3ф
&NULL_0,	
(unsigned char*)&TVENTON,  //Рег192  Твент.включения
&NULL_0,	
(unsigned char*)&TVENTOFF, //Рег193  Твент.выключения
&NULL_0,	
(unsigned char*)&RELEVENTSIGN, //Рег194  датчик вент. 0-Tакб, 1-Твнешн., 2-Тбпс
&NULL_0,	
(unsigned char*)&NPN_OUT, //Рег195  откл. НПН 0-выкл, 1-реле вент., 2-реле авар.АКБ2
(unsigned char*)&UONPN+1,	//Рег196  Uоткл НПН 0,1В, 10,0-250,0В	
(unsigned char*)&UONPN,		//Рег196  Uоткл НПН 0,1В, 10,0-250,0В
(unsigned char*)&UVNPN+1,	//Рег197  Uвкл НПН 0,1В, 10,0-250,0В
(unsigned char*)&UVNPN,		//Рег197  Uвкл НПН 0,1В, 10,0-250,0В
&NULL_0,	
(unsigned char*)&TZNPN,	   //Рег198  задержка откл. НПН, 1с, 10-60
&NULL_0,	   //Рег199  контроль средн. точки, 1%, 0-50
&NULL_0,	   //UBM_AV
//РКИ
(unsigned char*)&r_iz_porog_pred+1,		 //Рег200  порог предупреждения
(unsigned char*)&r_iz_porog_pred,		 //Рег200  порог предупреждения
(unsigned char*)&r_iz_porog_error+1,	 //Рег201  порог аварии
(unsigned char*)&r_iz_porog_error,		 //Рег201  порог аварии
&NULL_0,	
(unsigned char*)&asymmetry_porog,		//Рег202  порог асимметрии в %
&NULL_0,	
(unsigned char*)&u_asymmetry_porog_up,	 //Рег203  порог асимметрии в вольтах >1MOm
&NULL_0,	
(unsigned char*)&u_asymmetry_porog,		 //Рег204  порог асимметрии в вольтах
&NULL_0,	
(unsigned char*)&u_asymmetry_porog_down, //Рег205  порог асимметрии в вольтах <20kOm
(unsigned char*)&porog_u_in+1,			 //Рег206  порог Uшины
(unsigned char*)&porog_u_in,			 //Рег206  порог Uшины
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
(unsigned char*)&BAT_C_NOM[0]+1,		//Рег210  Емкость батареи №1 (1А*ч)
(unsigned char*)&BAT_C_NOM[0],			//Рег210  Емкость батареи №1 (1А*ч)
(unsigned char*)&BAT_C_NOM[1]+1,		//Рег211  Емкость батареи №2 (1А*ч)
(unsigned char*)&BAT_C_NOM[1],			//Рег211  Емкость батареи №2 (1А*ч)
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
&NULL_0,
};




