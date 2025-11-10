

//#define HXTAL_VALUE	10000000U
#include "global_include.h"

#include <stdio.h>
#include <stdint.h>
#include "rtl.h"
#include "gd32f20x.h"
//#include "gd32f207c_eval.h"

#include "systick.h"
//#include "mcu_depend_things.h"
//#include "main.h"
#include "simbol.h"
#include "common_func.h"
#include "AGM1232_uku20720.h"
#include "25lc640.h"
#include "ad7705.h"
#include "rtc.h"
#include "ret.h"
#include "avar_hndl.h"
#include "gran.h"
#include "can0.h"

#include "mess.h"
//#include "control.h"
#include "plug.h"
#include "curr_version.h"
#include "modbus.h"
#include "eeprom_map.h"
#include "MODBUS_RTU.h"
#include "memo.h"

//***********************************************
//Таймер
char b10000Hz,b1000Hz,b2000Hz,b100Hz,b50Hz,b10Hz,b5Hz,b2Hz,b1Hz,b1min;
short t0cnt,t0cnt0,t0cnt1,t0cnt2,t0cnt3,t0cnt4,t0cnt5,t0cnt6,t0_cnt7,t0_cnt_min,t0cntMin;
char bFL5,bFL2,bFL,bFL_,bTPS;
signed short main_10Hz_cnt=0;
signed short main_1Hz_cnt=0;

//***********************************************
//Индикация

char lcd_buffer[LCD_SIZE+100]={"Hello World   Мама мыла раму"};
signed char parol[3];
char phase;
char lcd_bitmap[1024];
char dig[5];
char dumm_ind[20];
stuct_ind a_ind,b_ind[10],c_ind;
char dumm_ind_[20];
char zero_on;
char mnemo_cnt=50;
char simax;
short av_j_si_max;
const char ABCDEF[]={"0123456789ABCDEF"};
const char sm_mont[13][4]={"   ","янв","фев","мар","апр","май","июн","июл","авг","сен","окт","ноя","дек"}; //
signed short ptr_ind=0;
signed short ind_pointer=0;
char *show_mess_p1,*show_mess_p2,*show_mess_p3,*show_mess_p4;
char show_mess_cnt;
short show_mess_number_;
char show_mess_komma;

//***********************************************
//Время

short RTC_YEAR=22, RTC_MONTH, RTC_DAY;
short RTC_HOUR, RTC_MIN, RTC_SEC;

//***********************************************
//АЦП
long adc_buff[16][16];
signed short adc_buff_max[12],adc_buff_min[12]={5000,5000,5000,5000,5000,5000,5000,5000,5000,5000},unet_buff_max,unet_buff_min=5000;
char adc_self_ch_cnt,adc_ch_net;
short adc_buff_[16];
char adc_cnt,adc_cnt1,adc_ch,adc_ch_cnt;
short zero_cnt;
enum_adc_stat adc_stat=asCH;
unsigned short net_buff[32],net_buff_,net_metr_buff_[3];
char net_buff_cnt;
short ADWR,period_cnt,non_zero_cnt;
char rele_stat;
char bRELE_OUT;
signed short adc_self_ch_buff[3],adc_self_ch_disp[3];
long main_power_buffer[8],main_power_buffer_;
short adc_result;
short main_power_buffer_cnt;
short adc_gorb_cnt,adc_zero_cnt;
char adc_window_flag;
short adc_window_cnt;
short adc_net_buff_cnt;

//**********************************************
//Коэффициенты, отображаемые из EEPROM
signed short Ktsrc[2];
signed short Kusrc[2];
signed short Kisrc[2];
signed short Ki0src[2];
signed short Kubat[2];
signed short Kubatm[2];
unsigned short Kibat0[2];
signed short Kibat1[2];
signed short Ktbat[2];
signed short Kunet;
signed short Kunet_ext[3];
signed short Ktext[3];
signed short Kuload;
signed short KunetA;
signed short KunetB;
signed short KunetC;
signed short Kubps;
signed short Kuout=2;

signed short MAIN_IST;
signed short UMAX;
signed short UB0;
signed short UB20;
signed short TMAX;
signed short TSIGN;
signed short AV_OFF_AVT;
signed short USIGN;
signed short UMN;
signed short UMAXN;
signed short ZV_ON;
signed short IKB;
//signed short KVZ;
signed short UVZ;
signed short IMAX_VZ;
signed short IMAX;
signed short IMIN;
signed short APV_ON;
signed short IZMAX;
signed short U0B;
signed short TZAS;
signed short VZ_HR;
signed short TBAT;
signed short U_AVT;
signed short DU;
signed short PAR;
signed short TBATMAX;
signed short TBATSIGN;
signed short UBM_AV;
signed short RELE_LOG;
signed short TBOXMAX;
signed short TBOXREG;
signed short TBOXVENTMAX;
signed short TLOADDISABLE;
signed short TLOADENABLE;
signed short TBATDISABLE;
signed short TBATENABLE;
signed short TVENTON;
signed short TVENTOFF;
signed short TWARMON;
signed short TWARMOFF;
enum_releventsign RELEVENTSIGN;
signed short TZNPN;
signed short UONPN;
signed short UVNPN;
signed short dUNPN;
enum_npn_out NPN_OUT;
enum_npn_sign NPN_SIGN;
signed short TERMOKOMPENS;
signed short TBOXVENTON; 
signed short TBOXVENTOFF;
signed short TBOXWARMON; 
signed short TBOXWARMOFF;
signed short BAT_TYPE;	//Тип батареи. 0 - обычная свинцовая, 1-литиевая COSLIGHT, 2-литиевая SACRED SUN , 3-литиевая ZTT
signed short DU_LI_BAT;	//Параметр, определяющий напряжение содержания литиевой батареи
signed short FORVARDBPSCHHOUR;	//Периодичностьсмены ведущего источника в часах. Если 0 - функция выключена и ведущий первый источник
signed short NUMBAT;
signed short NUMBAT_TELECORE;
signed short NUMIST;
signed short NUMINV;
signed short NUMDT;
signed short NUMSK;
signed short NUMEXT;
signed short NUMAVT;
signed short NUMMAKB;
signed short NUMBYPASS;
signed short NUMBDR;
signed short NUMENMV;
signed short NUMLVBD; //o_12
signed short NUMPHASE;
signed short SMART_SPC = 1;
signed short U_OUT_KONTR_MAX;
signed short U_OUT_KONTR_MIN;
signed short U_OUT_KONTR_DELAY;
signed short DOP_RELE_FUNC;
signed short CNTRL_HNDL_TIME;	//Постоянная времени регулирования источников для Телекора
signed short USODERG_LI_BAT;	//Напряжение содержания литиевой батареи
signed short QSODERG_LI_BAT;	//Заряд при котором начинает действовать напряжение содержания литиевой батареи
signed short TVENTMAX;			//Максимальный ресурс вентилятора
signed short ICA_EN;			//Включенность режима выравнивания токов ИПС
signed short ICA_CH;			//Канал связи для выравнивания токов, 0 - MODBUS, 1 - MODBUS-TCP
signed short ICA_MODBUS_ADDRESS;//Адрес ведомого для выравнивания токов по шине MODBUS-RTU
signed short ICA_MODBUS_TCP_IP1,ICA_MODBUS_TCP_IP2,ICA_MODBUS_TCP_IP3,ICA_MODBUS_TCP_IP4;	//IP ведомого для выравнивания токов по шине MODBUS-TCP
signed short ICA_MODBUS_TCP_UNIT_ID;	//UNIT ID ведомого для выравнивания токов по шине MODBUS-TCP
signed short PWM_START;			//Начальный шим для ЭЛТЕХа
signed short KB_ALGORITM;		//2-х или 3-х ступеннчатый алгоритм проверки цепи батареи
signed short REG_SPEED;			//скорость регулирования, 1- стандартная, 2,3,4,5- замедленная в 2,3,4,5 раз
enum_apv_on APV_ON1,APV_ON2;
signed short APV_ON2_TIME;
signed short RS485_QWARZ_DIGIT;
signed short UVENTOFF;			//Напряжение (1в) при котором выключится вентиляция после окончания ВЗ или УСКЗ
signed short VZ_KIND;			//Тип выравнивающего заряда, 0 - обычный(исторический, повышение напряжения на время), 
								//1- высоковольтный, с контролем вентиляции и запросами к оператору
signed short SNTP_ENABLE;
signed short SNTP_GMT;

signed short NUMBAT_FSO;
signed short UKU_FSO_VENT_VALID_CNTRL;
#ifdef UKU_FSO_MINI
signed short UKU_FSO_MINI_SIGN_MODE;
signed short UKU_FSO_MINI_SIGN_D1_Q;
signed short UKU_FSO_MINI_SIGN_D5_Q;
signed short UKU_FSO_MINI_SIGN_D1_U;
signed short UKU_FSO_MINI_SIGN_D5_U;
signed short UKU_FSO_MINI_SIGN_GIST;

char uku_fso_D1_stat;
char uku_fso_D2_stat;
char uku_fso_D5_stat;
char uku_fso_SYSOK_stat;
short uku_fso_D1_cnt;
short uku_fso_D5_cnt;
#endif //UKU_FSO_MINI

signed short UZ_U;
signed short UZ_IMAX;
signed short UZ_T;

signed short FZ_U1;
signed short FZ_IMAX1;
signed short FZ_T1;
signed short FZ_ISW12;
signed short FZ_U2;
signed short FZ_IMAX2;
signed short FZ_T2;

signed short RELE_SET_MASK[4]={1,2,3,4};

enum_bat_is_on BAT_IS_ON[2];
signed short BAT_DAY_OF_ON[2];
signed short BAT_MONTH_OF_ON[2];
signed short BAT_YEAR_OF_ON[2];
signed short BAT_C_NOM[2];
signed short BAT_RESURS[2];
signed short BAT_C_REAL[2];
//signed short BAT_TYPE[2];

unsigned short AUSW_MAIN;
unsigned long AUSW_MAIN_NUMBER;
unsigned short AUSW_DAY;
unsigned short AUSW_MONTH;
unsigned short AUSW_YEAR;
unsigned short AUSW_UKU;
unsigned short AUSW_UKU_SUB;
unsigned long AUSW_UKU_NUMBER;
unsigned long	AUSW_BPS1_NUMBER;
unsigned long  AUSW_BPS2_NUMBER;
unsigned short AUSW_RS232;
unsigned short AUSW_PDH;
unsigned short AUSW_SDH;
unsigned short AUSW_ETH;

signed short TMAX_EXT_EN[3];
signed short TMAX_EXT[3];
signed short TMIN_EXT_EN[3];
signed short TMIN_EXT[3];
signed short T_EXT_REL_EN[3];
signed short T_EXT_ZVUK_EN[3];
signed short T_EXT_LCD_EN[3];
signed short T_EXT_RS_EN[3];

signed short SK_SIGN[4];
signed short SK_REL_EN[4];
signed short SK_ZVUK_EN[4];
signed short SK_LCD_EN[4];
signed short SK_RS_EN[4];

enum_avz AVZ;

unsigned short HOUR_AVZ;
unsigned short MIN_AVZ;
unsigned short SEC_AVZ;
unsigned short DATE_AVZ;
unsigned short MONTH_AVZ;
unsigned short YEAR_AVZ;
unsigned short AVZ_TIME;

enum_mnemo_on MNEMO_ON;
unsigned short MNEMO_TIME;

signed short POWER_CNT_ADRESS;

signed short ETH_IS_ON;
signed short ETH_DHCP_ON;
signed short ETH_IP_1;
signed short ETH_IP_2;
signed short ETH_IP_3;
signed short ETH_IP_4;
signed short ETH_MASK_1;
signed short ETH_MASK_2;
signed short ETH_MASK_3;
signed short ETH_MASK_4;
signed short ETH_TRAP1_IP_1;
signed short ETH_TRAP1_IP_2;
signed short ETH_TRAP1_IP_3;
signed short ETH_TRAP1_IP_4;
signed short ETH_TRAP2_IP_1;
signed short ETH_TRAP2_IP_2;
signed short ETH_TRAP2_IP_3;
signed short ETH_TRAP2_IP_4;
signed short ETH_TRAP3_IP_1;
signed short ETH_TRAP3_IP_2;
signed short ETH_TRAP3_IP_3;
signed short ETH_TRAP3_IP_4;
signed short ETH_TRAP4_IP_1;
signed short ETH_TRAP4_IP_2;
signed short ETH_TRAP4_IP_3;
signed short ETH_TRAP4_IP_4;
signed short ETH_TRAP5_IP_1;
signed short ETH_TRAP5_IP_2;
signed short ETH_TRAP5_IP_3;
signed short ETH_TRAP5_IP_4;

signed short ETH_SNMP_PORT_READ;
signed short ETH_SNMP_PORT_WRITE;

signed short ETH_GW_1;
signed short ETH_GW_2;
signed short ETH_GW_3;
signed short ETH_GW_4;

signed short RELE_VENT_LOGIC;

signed short MODBUS_ADRESS;
signed short MODBUS_BAUDRATE;
//signed short MODBUS_PARITY;
signed short BAT_LINK;

#ifdef UKU_ZVU
signed short BAT_C_POINT_1_6;  	//Емкость батареи при разряде 1/6 часа
signed short BAT_C_POINT_1_2;  	//Емкость батареи при разряде 1/2 часа
signed short BAT_C_POINT_1;		//Емкость батареи при разряде 1 час
signed short BAT_C_POINT_3;		//Емкость батареи при разряде 3 часа
signed short BAT_C_POINT_5;		//Емкость батареи при разряде 5 часов
signed short BAT_C_POINT_10;	//Емкость батареи при разряде 10 часов
signed short BAT_C_POINT_20;	//Емкость батареи при разряде 20 часов
signed short BAT_U_END_1_6;  	//Конечное напряжение батареи при разряде 1/6 часа
signed short BAT_U_END_1_2;  	//Конечное напряжение батареи при разряде 1/2 часа
signed short BAT_U_END_1;  		//Конечное напряжение батареи при разряде 1 час
signed short BAT_U_END_3;  		//Конечное напряжение батареи при разряде 3 часа
signed short BAT_U_END_5;  		//Конечное напряжение батареи при разряде 5 часов
signed short BAT_U_END_10;  	//Конечное напряжение батареи при разряде 10 часов
signed short BAT_U_END_20;  	//Конечное напряжение батареи при разряде 20 часов
signed short BAT_C_POINT_NUM_ELEM;	//Количество элементов в батарее
signed short BAT_K_OLD;			//Коэффициент старения батареи
#endif

signed short SP_CH_VENT_BLOK;
signed short VZ_CH_VENT_BLOK;

//***********************************************
// oleg_start
unsigned char ver_soft;
unsigned short r_iz_plus, r_iz_minus, r_iz_porog_pred, r_iz_porog_error;
unsigned char asymmetry;
unsigned short v_plus, v_minus, u_asymmetry, Ubus;	//o_3
unsigned int sk1_24;
unsigned short Iddt_porog_pred, Iddt_porog_error, Iddt[24]/*, Rddt[24]*/;
unsigned char n_error_ddt_uku, u_rki;
unsigned short Rddt[8][4];
unsigned char count_Iddt; // количество датчиков тока
unsigned char count_mess_rki;  // номер запроса пакетов	 РКИ
unsigned char no_rki; // нет связи с РКИ
unsigned char num_rki; // количество РКИ
unsigned char command_rki; //команда для РКИ
unsigned char ddt_error; // нет связи с дат тока  
unsigned short status_izm_r;	// аварии измерения изоляции
unsigned int sk_alarm/*, status_di1, status_di2*/; // авария СК, ток пред, ток аварии
unsigned char type_rki; // 0-маленькое РКИ, 1-большое РКИ
unsigned char asymmetry_porog;
unsigned short porog_u_in;
unsigned char uku_or_rki; //индикация аварий уку или рки
unsigned char u_asymmetry_porog_up, u_asymmetry_porog, u_asymmetry_porog_down;
unsigned char kalibr_r_most;
unsigned char sk1_24_table[24], sk_alarm_table[24], ddt_error_table[8]; //o_3 
unsigned char rki_zapros;//o_14
unsigned char bdr_zapros, lvbd_zapros, net_in_zapros; //запрос с блоков 1 раз в секунду //o_15

						// сетевые вводы
unsigned short net_in_u1_a, net_in_u1_b, net_in_u1_c, net_in_i1_a, net_in_i1_b, net_in_i1_c;
unsigned short net_in_p1_a, net_in_p1_b, net_in_p1_c, net_in_s1_a, net_in_s1_b, net_in_s1_c; 
unsigned short net_in_f1; 
unsigned short net_in_u2_a, net_in_u2_b, net_in_u2_c, net_in_i2_a, net_in_i2_b, net_in_i2_c;
unsigned short net_in_p2_a, net_in_p2_b, net_in_p2_c, net_in_s2_a, net_in_s2_b, net_in_s2_c; 
unsigned short net_in_f2;
unsigned char count_mess_net_in;  // номер запроса пакетов
unsigned char num_net_in; // количество сетевых вводов
unsigned char no_net_in; // нет связи с сетевыми вводами
unsigned char command_net_in;
unsigned char priority_net_in;// приоритет ввода
unsigned short u_min_net_in, u_max_net_in, i_min_net_in;// установки сетевых вводов
unsigned char hysteresis_net_in;
unsigned short t_inclusion_net_in, t_shutdown_net_in;

unsigned char count_reg_enmv, count_bit_enmv, enmv_puts_en, delay_enmv_puts;  

//o_12_s
unsigned char enmv_modbus_adress[8], cnt_enmv_modbus_adress;

//------- LVBD
unsigned char LVBD_status, lvbd_num_alarm_status;
unsigned char no_lvbd; // нет связи с LVBD
unsigned short lvbd_Uload, lvbd_Uakb;
unsigned char  ver_soft_lvbd;
unsigned short LVBD_porog_U1, LVBD_porog_U2, LVBD_Uload_rele_en, LVBD_Uakb_rele_en;//пороги
unsigned short LVBD_speed_rs485;
unsigned char LVBD_adress_rs485, LVBD_mode_rele_enable, LVBD_num_meas;//адрес модбас, режим реле, число измерений для аварии
unsigned char count_mess_lvbd, command_lvbd;
unsigned short data_lvbd; 
//o_12_e

//**********************************************
//Работа с БПСами
char num_of_wrks_bps;
char bps_all_off_cnt,bps_mask_off_cnt,bps_mask_on_off_cnt;
char bps_hndl_2sec_cnt;
unsigned bps_on_mask,bps_off_mask;
char num_necc_up,num_necc_down;
unsigned char sh_cnt0,b1Hz_sh;
signed short num_necc;
//signed short num_necc_Imax;
//signed short num_necc_Imin;
//signed short cnt_num_necc;

//***********************************************
//Состояние батарей
BAT_STAT bat[2],bat_ips[2];
signed short		bat_u_old_cnt;
signed short 		Ib_ips_termokompensat[2];
signed short		Ib_ips_termokompensat_temp[2];
char ips_bat_av_stat[2]={0,0};
char ips_bat_av_vzvod[2]={0,0};
signed short Isumm;
signed short Isumm_;
signed short u_necc,u_necc_,u_necc_up,u_necc_dn;
signed mat_temper;

//***********************************************
//Состояние нагрузки
signed short load_U;
signed short load_I;

//***********************************************
//Состояние выхода
signed short bps_U;
signed short out_U;
signed short bps_I;
signed short bps_I_phantom;

//***********************************************
//Состояние первичной сети
signed short net_U,net_Ustore,net_Ua,net_Ub,net_Uc, net_Umax, net_Ustore_max; //o_10
char bFF,bFF_;
signed short net_F,hz_out,hz_out_cnt,net_F3;
signed char unet_drv_cnt;	//Счетчик на снижение первичного наряжеия
signed char unet_max_drv_cnt; //Счетчик на превышение первичного наряжеия
char net_av;
short net_av_2min_timer=0;

//***********************************************
//Состояние внешних датчиков
//signed short tout[4];
char tout_max_cnt[4],tout_min_cnt[4];
enum_tout_stat tout_stat[4];
signed short t_ext[3];

signed char sk_cnt_dumm[4],sk_cnt[4],sk_av_cnt[4];
enum_sk_stat sk_stat[4]={ssOFF,ssOFF,ssOFF,ssOFF},sk_stat_old[4]={ssOFF,ssOFF,ssOFF,ssOFF};
enum_sk_av_stat sk_av_stat[4]={sasOFF,sasOFF,sasOFF,sasOFF},sk_av_stat_old[4];
signed short t_box,t_box_warm,t_box_vent;
char TELECORE2017_EXT_VENT_PWM,TELECORE2017_INT_VENT_PWM;
char ND_EXT[3];

//***********************************************
//Звуки
extern char beep_cnt;
char bSILENT;

//-----------------------------------------------
//Показания АЦП на плате измерения тока батареи
signed long ibat_metr_buff_[2][2];
short bIBAT_SMKLBR[2];
short bIBAT_SMKLBR_cnt[2];
short ibat_metr_cnt[2];

//**********************************************
//Работа с кнопками 
uint8_t but;                            
char but_n,but_s;
char but0_cnt;
char but1_cnt;
char but_onL_temp;
char speed,l_but,n_but;

//-----------------------------------------------
//Сброс
char bRESET=0;
char bRESET_EXT=0;
char ext_can_cnt;
char bRESET_INT_WDT=0;
char bRESET_EXT_WDT=0;

//***********************************************
//Текстовые константы
const char sm_[]	={"                    "};
const char sm_exit[]={" Выход              "};
const char sm_time[]={" 0%:0^:0& 0</>  /0{ "};

//***********************************************
//LVBD
unsigned char LVBD_status, lvbd_num_alarm_status;
unsigned char no_lvbd; // iao nayce n LVBD
unsigned short lvbd_Uload, lvbd_Uakb;
unsigned char  ver_soft_lvbd;
unsigned short LVBD_porog_U1, LVBD_porog_U2, LVBD_Uload_rele_en, LVBD_Uakb_rele_en;//ii?iae
unsigned short LVBD_speed_rs485;
unsigned char LVBD_adress_rs485, LVBD_mode_rele_enable, LVBD_num_meas;//aa?an iiaaan, ?a?ei ?aea, ?enei ecia?aiee aey aaa?ee
unsigned char count_mess_lvbd, command_lvbd;
unsigned short data_lvbd; 

//***********************************************
//Состояние источников
BPS_STAT bps[35];

//-----------------------------------------------
//Установка напряжения автономной работы
enum_uavt_set_stat uavt_set_stat=uassOFF, uavt_set_stat_old=uassOFF;
enum_uavt_set_result_stat uavt_set_result_stat=uasrsGOOD;
short u_max_temp,u_min_temp;
char  uavt_bps_pntr;
char  uavt_error_bps=100;
char avt_plazma;
char avt_error_bps;
char uavt_set_error_cnt;

//-----------------------------------------------
//Состояние вводов
signed short vvod_pos;

//-----------------------------------------------
//Плата расширения
signed short adc_buff_ext_[3];
unsigned short Uvv[3];
unsigned short Uvv0;
short pos_vent;
short t_ext_can;
char t_ext_can_nd;

//-----------------------------------------------
//Плата расширения 2
char eb2_data[30];
short eb2_data_short[10];
short Uvv_eb2[3],Upes_eb2[3];
short Kvv_eb2[3],Kpes_eb2[3];

//-----------------------------------------------
//Климатконтроль и вентиляторы
signed short main_vent_pos;
signed char t_box_cnt=0;
enum_mixer_vent_stat mixer_vent_stat=mvsOFF;
INT_BOX_TEMPER ibt;
enum_tbatdisable_stat tbatdisable_stat=tbdsON;
enum_tloaddisable_stat tloaddisable_stat=tldsON;
enum_av_tbox_stat av_tbox_stat=atsOFF;
signed short av_tbox_cnt;
char tbatdisable_cmnd=20,tloaddisable_cmnd=22;
short tbatdisable_cnt,tloaddisable_cnt;

//-----------------------------------------------
//Работа со щетчиком
signed long power_summary;
signed short power_current;
signed long power_summary_tempo,power_summary_tempo_old;
signed short power_current_tempo,power_current_tempo_old;
char powerSummaryCnt;
char powerCurrentCnt;

//***********************************************
//Мониторы АКБ
MAKB_STAT makb[4];

//-----------------------------------------------
//Блок выносной реле
char bdr_transmit_stat;
char bdr_avar_stat;

//-----------------------------------------------
//Выравнивание токов ИПС
char ica_plazma[10];
char ica_timer_cnt;
signed short ica_my_current;
signed short ica_your_current;
signed short ica_u_necc;
signed short ica_cntrl_hndl;
signed short ica_cntrl_hndl_cnt;
signed short ica_connect_cnt;
U8 tcp_soc_avg;
U8 tcp_connect_stat;

//-----------------------------------------------
//Ускоренный заряд
signed short speedChrgCurr;			//максимальный ток ускоренного заряда, отображение из ЕЕПРОМ
signed short speedChrgVolt;			//максимальное напряжение ускоренного заряда, отображение из ЕЕПРОМ
signed short speedChrgTimeInHour; 		//максимальное время ускоренного заряда в часах, отображение из ЕЕПРОМ
signed short speedChrgAvtEn;	    		//Автоматическое включение Ускоренного заряда включено/выключено
signed short speedChrgDU;	    		//Просадка напряжения необходимая для включения ускоренного заряда
signed short speedChIsOn;			//Текущее состояние ускоренного заряда вкл/выкл
signed long  speedChTimeCnt;			//Счетчик времени прямой ускоренного заряда
signed short speedChrgBlckSrc;		//Источник сигнала блокировки, 0-выкл., 1-СК1, 2-СК2
signed short speedChrgBlckLog;		//Логика сигнала блокировки, 1 - блокировка по замкнутому СК, 0 - по разомкнутому
signed short speedChrgBlckStat;		//Сигнал блокировки для выравнивающего и ускоренного заряда.
char  	   speedChrgShowCnt;		//Счетчик показа информационного сообщения

//-----------------------------------------------
//Высоковольтный выравнивающий заряд
enum_hv_vz_stat hv_vz_stat=hvsOFF,hv_vz_stat_old;
short hv_vz_stat_cnt;
long hv_vz_wrk_cnt;
long hv_vz_up_cnt;

//-----------------------------------------------
//Новый ускоренный заряд
enum_sp_ch_stat sp_ch_stat=scsOFF,sp_ch_stat_old;
short sp_ch_stat_cnt;
long sp_ch_wrk_cnt;
char speedChargeStartCnt=0;

//-----------------------------------------------
//Контроль выходного напряжения
signed short outVoltContrHndlCnt;		//Счетчик, считает в плюс в случае выполнения условия аварии
signed short outVoltContrHndlCnt_;		//Счетчик, считает в плюс в случае отсутствия выполнения условия аварии
char uout_av;

//-----------------------------------------------
//Состояние контролируемых автоматов нагрузки 
enum_avt_stat avt_stat[12],avt_stat_old[12];

//-----------------------------------------------
//Контроль заряда
char sign_U[2],sign_I[2];
char superviser_cnt;

//-----------------------------------------------
//Управление низкоприоритетной нагрузкой
signed short npn_tz_cnt;
enum_npn_stat npn_stat=npnsON,load_off_stat=npnsON;
signed short load_off_cnt;

//-----------------------------------------------
//Блокировка ИПС
signed short ipsBlckSrc;
signed short ipsBlckLog;
signed short ipsBlckStat;

//-----------------------------------------------
//Определения источника энергии (батарея или сеть)
enum_bat_net_src bns_state=bnsNET;
short bns_state_cnt=0;
short BNS_I;
short BNS_T;

//***********************************************
//Литиевые АКБ
LAKB_STAT lakb[3];
char lakb_damp[1][42];
char bLAKB_KONF_CH=0;
char bLAKB_KONF_CH_old=0;
char lakb_ison_mass[7];
short lakb_mn_ind_cnt;
char bLAKB_KONF_CH_EN;
//char bRS485ERR;
short LBAT_STRUKT;
char lakb_error_cnt;		//счетчик неправильного показания ннапряжения батареи
short numOfPacks,numOfPacks_,post_length_;
short numOfCells, numOfTemperCells, baseOfData;
short lakb_stat_comm_error;	//аварийность канала связи с литиевыми батареями. 0 означает исправность платы расширения и наличие связи со всеми литиевыми батареями
short lakbNotErrorNum;		//колличество литиевых батарей с исправной связью
short libat_comm_cnt;		//Счетчик аварийности канала связи с платой расширения
//short lakbKanErrorStat;		//Состояние аварийности канала связи с платой расширения

//***********************************************
//Тест
enum_tst_state tst_state[15];

//***********************************************
//Неразобранное
enum {wrkON=0x55,wrkOFF=0xAA}wrk;
char cnt_wrk;
signed short ibat_integr;
unsigned short av_beep,av_rele,av_stat;
char default_temp;
char ND_out[3];

//-----------------------------------------------
//Отладка
short plazma_SS;
short plazma_ad7705;
short plazma_25;
short can_rx_plazma;
short adc_plazma[10];
char spch_plazma[2];
short pvlk;

//-----------------------------------------------
void strobe(void)
{
int i;
rcu_periph_clock_enable(RCU_GPIOE);
gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);

gpio_bit_reset(GPIOE, GPIO_PIN_1);

for(i=0;i<1000;i++)
	{
	__nop();
	}
gpio_bit_set(GPIOE, GPIO_PIN_1);

}

//-----------------------------------------------
void strobediv10(void)
{
int i;
rcu_periph_clock_enable(RCU_GPIOE);
gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);

gpio_bit_reset(GPIOE, GPIO_PIN_1);

for(i=0;i<10;i++)
	{
	__nop();
	}
gpio_bit_set(GPIOE, GPIO_PIN_1);

}
//-----------------------------------------------
int fputc(int ch, FILE *f)
{
    usart_data_transmit(USART0, (uint8_t)ch);
    while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));

    return ch;
}

//-----------------------------------------------
void parol_init(void)
{
parol[0]=0;
parol[1]=0;
parol[2]=0;
sub_ind=0;
}


//-----------------------------------------------	 
void def_sgep_ips_set(short num_of_cell)
{
lc640_write_int(EE_SNTP_ENABLE,3);
lc640_write_int(EE_SNTP_GMT,9);

lc640_write_int(EE_NUMBAT,1);
lc640_write_int(EE_NUMIST,2);
lc640_write_int(EE_NUMDT,1);
lc640_write_int(EE_NUMMAKB,0);
lc640_write_int(EE_NUMSK,0);
lc640_write_int(EE_NUM_RKI,0);
lc640_write_int(EE_NUM_NET_IN,0);
lc640_write_int(EE_NUMBDR,0);

lc640_write_int(EE_BAT_C_POINT_NUM_ELEM,num_of_cell*6);
lc640_write_int(EE_BAT_C_POINT_20,1500);
lc640_write_int(EE_BAT_C_POINT_10,1500);
lc640_write_int(EE_BAT_C_POINT_5,1480);
lc640_write_int(EE_BAT_C_POINT_3,1410);
lc640_write_int(EE_BAT_C_POINT_1,1140);
lc640_write_int(EE_BAT_C_POINT_1_2,945);
lc640_write_int(EE_BAT_C_POINT_1_6,550);

lc640_write_int(EE_BAT_U_END_20,108*num_of_cell);
lc640_write_int(EE_BAT_U_END_10,108*num_of_cell);
lc640_write_int(EE_BAT_U_END_5,105*num_of_cell);
lc640_write_int(EE_BAT_U_END_3,102*num_of_cell);
lc640_write_int(EE_BAT_U_END_1,99*num_of_cell);
lc640_write_int(EE_BAT_U_END_1_2,96*num_of_cell);
lc640_write_int(EE_BAT_U_END_1_6,96*num_of_cell);

if(num_of_cell==17)
	{
	lc640_write_int(EE_UB0,2363);
	lc640_write_int(EE_UB20,2295);
	lc640_write_int(EE_USIGN,178);
	}
else if(num_of_cell==18)
	{
	lc640_write_int(EE_UB0,2502);
	lc640_write_int(EE_UB20,2430);
	lc640_write_int(EE_USIGN,189);
	}
else if(num_of_cell==20)
	{
	lc640_write_int(EE_UB0,2780);
	lc640_write_int(EE_UB20,2700);
	lc640_write_int(EE_USIGN,210);
	}
lc640_write_int(EE_IKB,20);
lc640_write_int(EE_IZMAX,150); 
lc640_write_int(EE_TBATMAX,50); 
lc640_write_int(EE_TBATSIGN,40);
lc640_write_int(EE_TBAT,60);
 
if(num_of_cell==17)
	{
	lc640_write_int(EE_UVENTOFF,250);
	lc640_write_int(EE_UVZ,2448);
	}
else if(num_of_cell==18)
	{
	lc640_write_int(EE_UVENTOFF,250);
	lc640_write_int(EE_UVZ,2560);
	}
else if(num_of_cell==20)
	{
	lc640_write_int(EE_UVENTOFF,278);
	lc640_write_int(EE_UVZ,2880);
	}
lc640_write_int(EE_IMAX_VZ,150);
lc640_write_int(EE_VZ_HR,48);

if(num_of_cell==17)
	{
	lc640_write_int(EE_SPEED_CHRG_CURR,250);
	lc640_write_int(EE_SPEED_CHRG_VOLT,2295);

	}
else if(num_of_cell==18)
	{
	lc640_write_int(EE_SPEED_CHRG_CURR,250);
	lc640_write_int(EE_SPEED_CHRG_VOLT,2430);

	}
else if(num_of_cell==20)
	{
	lc640_write_int(EE_SPEED_CHRG_CURR,210);
	lc640_write_int(EE_SPEED_CHRG_VOLT,2700);
	}
lc640_write_int(EE_SPEED_CHRG_TIME,5);
lc640_write_int(EE_SPEED_CHRG_D_U,10);	
lc640_write_int(EE_SPEED_CHRG_BLOCK_SRC,0);
lc640_write_int(EE_SPEED_CHRG_AVT_EN,1);
lc640_write_int(EE_BAT_K_OLD,100);
lc640_write_int(EE_ZV_ON,0);
lc640_write_int(EE_AV_OFF_AVT,1);
lc640_write_int(EE_APV_ON1,apvON);
lc640_write_int(EE_APV_ON2,apvON);
lc640_write_int(EE_APV_ON2_TIME,1);
lc640_write_int(EE_PAR,1);

if(num_of_cell==17)
	{
	lc640_write_int(EE_UMAX,2600);
	lc640_write_int(EE_DU,1200);

	}
else if(num_of_cell==18)
	{
	lc640_write_int(EE_UMAX,2700);
	lc640_write_int(EE_DU,1330);

	}
else if(num_of_cell==20)
	{
	lc640_write_int(EE_UMAX,3000);
	lc640_write_int(EE_DU,1580);
	}
lc640_write_int(EE_UMN,187);
lc640_write_int(EE_IMAX,80);
lc640_write_int(EE_IMIN,50);
lc640_write_int(EE_TZAS,3);
lc640_write_int(EE_TMAX,80);
lc640_write_int(EE_TSIGN,70);

if(num_of_cell==17)
	{
	lc640_write_int(EE_U_OUT_KONTR_MAX,2600);
	lc640_write_int(EE_U_OUT_KONTR_MIN,1750);
	lc640_write_int(EE_U_OUT_KONTR_DELAY,100);
	lc640_write_int(EE_AUSW_MAIN,22011);
	}
else if(num_of_cell==18)
	{
	lc640_write_int(EE_U_OUT_KONTR_MAX,2600);
	lc640_write_int(EE_U_OUT_KONTR_MIN,1870);
	lc640_write_int(EE_U_OUT_KONTR_DELAY,100);
	lc640_write_int(EE_AUSW_MAIN,22011);
	}
else if(num_of_cell==20)
	{
	lc640_write_int(EE_U_OUT_KONTR_MAX,2900);
	lc640_write_int(EE_U_OUT_KONTR_MIN,1870);
	lc640_write_int(EE_U_OUT_KONTR_DELAY,100);
	lc640_write_int(EE_AUSW_MAIN,22011);
	}
lc640_write_int(EE_TERMOKOMP,1);
lc640_write_int(EE_FORVARDBPSCHHOUR,24);
lc640_write_int(EE_DOP_RELE_FUNC,1);
lc640_write_int(EE_IPS_BLOCK_SRC,0);
lc640_write_int(EE_TVENTMAX,6000);
lc640_write_int(EE_ICA_EN,0);
lc640_write_int(EE_PWM_START,50);
lc640_write_int(EE_KB_ALGORITM,3);
lc640_write_int(EE_REG_SPEED,1);
}

//-----------------------------------------------
void def_set(int umax__,int ub0__,int ub20__,int usign__,int imax__,int uob__,int numi,int _uvz)
{
;
lc640_write_int(EE_NUMIST,numi);
lc640_write_int(EE_NUMINV,0);
//lc640_write_int(EE_NUMDT,0);
//lc640_write_int(EE_NUMSK,0);
lc640_write_int(EE_MAIN_IST,0);
lc640_write_int(EE_PAR,1);
lc640_write_int(EE_TBAT,60);
lc640_write_int(EE_UMAX,umax__);
lc640_write_int(EE_DU,ub20__/2);
lc640_write_int(EE_UB0,ub0__);
lc640_write_int(EE_UB20,ub20__);
lc640_write_int(EE_TSIGN,70);
lc640_write_int(EE_TMAX,80);
//lc640_write_int(EE_C_BAT,180);
lc640_write_int(EE_USIGN,usign__);
lc640_write_int(EE_UMN,187);
lc640_write_int(EE_ZV_ON,0);
lc640_write_int(EE_IKB,10);
//lc640_write_int(EE_KVZ,1030);
lc640_write_int(EE_UVZ,_uvz);
lc640_write_int(EE_IMAX,imax__);
lc640_write_int(EE_IMIN,(imax__*8)/10);
//lc640_write_int(EE_APV_ON,apvON);
lc640_write_int(EE_APV_ON1,apvON);
lc640_write_int(EE_APV_ON2,apvON);
lc640_write_int(EE_APV_ON2_TIME,1);
lc640_write_int(EE_IZMAX,160);
lc640_write_int(EE_U0B,uob__);
lc640_write_int(EE_TZAS,3);
lc640_write_int(EE_TBATMAX,50);  
lc640_write_int(EE_TBATSIGN,40);
lc640_write_int(EE_MNEMO_ON,mnON);
lc640_write_int(EE_MNEMO_TIME,30);	
lc640_write_int(EE_AV_OFF_AVT,1);
//lc640_write_int(EE_APV_ON1,apvOFF);



lc640_write_int(EE_TBOXMAX,70);
lc640_write_int(EE_TBOXVENTMAX,60);
lc640_write_int(EE_TBOXREG,25);
lc640_write_int(EE_TLOADDISABLE,80);
lc640_write_int(EE_TLOADENABLE,70);
lc640_write_int(EE_TBATDISABLE,91);
lc640_write_int(EE_TBATENABLE,80);

lc640_write_int(ADR_SK_SIGN[0],0);
lc640_write_int(ADR_SK_REL_EN[0],0);
lc640_write_int(ADR_SK_LCD_EN[0],0xffff);

lc640_write_int(ADR_SK_SIGN[1],0);
lc640_write_int(ADR_SK_REL_EN[1],0);
lc640_write_int(ADR_SK_LCD_EN[1],0xffff);

lc640_write_int(ADR_SK_SIGN[2],0);
lc640_write_int(ADR_SK_REL_EN[2],0);
lc640_write_int(ADR_SK_LCD_EN[2],0xffff);

lc640_write_int(ADR_SK_SIGN[3],0);
lc640_write_int(ADR_SK_REL_EN[3],0);
lc640_write_int(ADR_SK_LCD_EN[3],0xffff);

lc640_write_int(EE_UBM_AV,10);

lc640_write_int(EE_POS_VENT,11);
}

//-----------------------------------------------
void def_ips_set(short voltage)
{
if(voltage==24)
	{
	def_set(300,voltage,voltage,22,150,240,7,0);
	}
if(voltage==48)
	{
	def_set(600,voltage,voltage,44,100,480,7,0);
	}
if(voltage==60)
	{
	def_set(750,voltage,voltage,55,100,600,7,0);
	}

if(voltage==220)
	{
	def_set(2450,2366,2315,187,100,2200,2,2346);

	lc640_write_int(EE_NUMIST,2);
	lc640_write_int(EE_NUMINV,0);
//lc640_write_int(EE_NUMDT,0);
//lc640_write_int(EE_NUMSK,0);
	lc640_write_int(EE_MAIN_IST,0);
	lc640_write_int(EE_PAR,1);
	lc640_write_int(EE_TBAT,60);
	lc640_write_int(EE_UMAX,2450);
	lc640_write_int(EE_DU,2315/2);
	lc640_write_int(EE_UB0,2366);
	lc640_write_int(EE_UB20,2315);
	lc640_write_int(EE_TSIGN,70);
	lc640_write_int(EE_TMAX,80);
//lc640_write_int(EE_C_BAT,180);
	lc640_write_int(EE_USIGN,187);
	lc640_write_int(EE_UMN,187);
	lc640_write_int(EE_UMAXN,253);
	lc640_write_int(EE_ZV_ON,0);
	lc640_write_int(EE_IKB,20);
//lc640_write_int(EE_KVZ,1030);
	lc640_write_int(EE_UVZ,2346);
	lc640_write_int(EE_IMAX,80);
	lc640_write_int(EE_IMIN,50);
//lc640_write_int(EE_APV_ON,apvON);
	lc640_write_int(EE_APV_ON1,apvON);
	lc640_write_int(EE_APV_ON2,apvON);
	lc640_write_int(EE_APV_ON2_TIME,1);
	lc640_write_int(EE_IZMAX,160);
	lc640_write_int(EE_U0B,2200);
	lc640_write_int(EE_TZAS,3);
	lc640_write_int(EE_TBATMAX,50);  
	lc640_write_int(EE_TBATSIGN,40);
	lc640_write_int(EE_MNEMO_ON,mnON);
	lc640_write_int(EE_MNEMO_TIME,30);	
	lc640_write_int(EE_AV_OFF_AVT,1);
//lc640_write_int(EE_APV_ON1,apvOFF);



	lc640_write_int(EE_TBOXMAX,70);
	lc640_write_int(EE_TBOXVENTMAX,60);
	lc640_write_int(EE_TBOXREG,25);
	lc640_write_int(EE_TLOADDISABLE,80);
	lc640_write_int(EE_TLOADENABLE,70);
	lc640_write_int(EE_TBATDISABLE,91);
	lc640_write_int(EE_TBATENABLE,80);

	lc640_write_int(ADR_SK_SIGN[0],0);
	lc640_write_int(ADR_SK_REL_EN[0],0);
	lc640_write_int(ADR_SK_LCD_EN[0],0xffff);

	lc640_write_int(ADR_SK_SIGN[1],0);
	lc640_write_int(ADR_SK_REL_EN[1],0);
	lc640_write_int(ADR_SK_LCD_EN[1],0xffff);

	lc640_write_int(ADR_SK_SIGN[2],0);
	lc640_write_int(ADR_SK_REL_EN[2],0);
	lc640_write_int(ADR_SK_LCD_EN[2],0xffff);

	lc640_write_int(ADR_SK_SIGN[3],0);
	lc640_write_int(ADR_SK_REL_EN[3],0);
	lc640_write_int(ADR_SK_LCD_EN[3],0xffff);

	lc640_write_int(EE_UBM_AV,10);

	lc640_write_int(EE_POS_VENT,11);


	lc640_write_int(EE_DU,2315-1870);
	lc640_write_int(EE_U_AVT,2200);
	lc640_write_int(EE_IZMAX,20);
	lc640_write_int(EE_AUSW_MAIN,22033);
	lc640_write_int(EE_PAR,1);
	lc640_write_int(EE_MNEMO_ON,mnOFF);
	}

if(voltage==110)
	{
	def_set(1350,1270,1225,99,20,1220,2,1290);

	lc640_write_int(EE_NUMIST,2);
	lc640_write_int(EE_NUMINV,0);
//lc640_write_int(EE_NUMDT,0);
//lc640_write_int(EE_NUMSK,0);
	lc640_write_int(EE_MAIN_IST,0);
	lc640_write_int(EE_PAR,1);
	lc640_write_int(EE_TBAT,60);
	lc640_write_int(EE_UMAX,1350);
	lc640_write_int(EE_DU,1350/2);
	lc640_write_int(EE_UB0,1270);
	lc640_write_int(EE_UB20,1225);
	lc640_write_int(EE_TSIGN,70);
	lc640_write_int(EE_TMAX,80);
//lc640_write_int(EE_C_BAT,180);
	lc640_write_int(EE_USIGN,99);
	lc640_write_int(EE_UMN,187);
	lc640_write_int(EE_ZV_ON,0);
	lc640_write_int(EE_IKB,20);
//lc640_write_int(EE_KVZ,1030);
	lc640_write_int(EE_UVZ,1290);
	lc640_write_int(EE_IMAX,80);
	lc640_write_int(EE_IMIN,50);
//lc640_write_int(EE_APV_ON,apvON);
	lc640_write_int(EE_APV_ON1,apvON);
	lc640_write_int(EE_APV_ON2,apvON);
	lc640_write_int(EE_APV_ON2_TIME,1);
	lc640_write_int(EE_IZMAX,160);
	lc640_write_int(EE_U0B,1220);
	lc640_write_int(EE_TZAS,3);
	lc640_write_int(EE_TBATMAX,50);  
	lc640_write_int(EE_TBATSIGN,40);
	lc640_write_int(EE_MNEMO_ON,mnON);
	lc640_write_int(EE_MNEMO_TIME,30);	
	lc640_write_int(EE_AV_OFF_AVT,1);
//lc640_write_int(EE_APV_ON1,apvOFF);



	lc640_write_int(EE_TBOXMAX,70);
	lc640_write_int(EE_TBOXVENTMAX,60);
	lc640_write_int(EE_TBOXREG,25);
	lc640_write_int(EE_TLOADDISABLE,80);
	lc640_write_int(EE_TLOADENABLE,70);
	lc640_write_int(EE_TBATDISABLE,91);
	lc640_write_int(EE_TBATENABLE,80);

	lc640_write_int(ADR_SK_SIGN[0],0);
	lc640_write_int(ADR_SK_REL_EN[0],0);
	lc640_write_int(ADR_SK_LCD_EN[0],0xffff);

	lc640_write_int(ADR_SK_SIGN[1],0);
	lc640_write_int(ADR_SK_REL_EN[1],0);
	lc640_write_int(ADR_SK_LCD_EN[1],0xffff);

	lc640_write_int(ADR_SK_SIGN[2],0);
	lc640_write_int(ADR_SK_REL_EN[2],0);
	lc640_write_int(ADR_SK_LCD_EN[2],0xffff);

	lc640_write_int(ADR_SK_SIGN[3],0);
	lc640_write_int(ADR_SK_REL_EN[3],0);
	lc640_write_int(ADR_SK_LCD_EN[3],0xffff);

	lc640_write_int(EE_UBM_AV,10);

	lc640_write_int(EE_POS_VENT,11);


	lc640_write_int(EE_DU,1220-600);
	lc640_write_int(EE_U_AVT,1220);
	lc640_write_int(EE_IZMAX,20);
	lc640_write_int(EE_AUSW_MAIN,22033);
	lc640_write_int(EE_PAR,1);
	lc640_write_int(EE_MNEMO_ON,mnOFF);
	}

lc640_write_int(ADR_EE_BAT_IS_ON[0],bisOFF);
lc640_write_int(ADR_EE_BAT_DAY_OF_ON[0],RTC_DAY);
lc640_write_int(ADR_EE_BAT_MONTH_OF_ON[0],RTC_MONTH);
lc640_write_int(ADR_EE_BAT_YEAR_OF_ON[0],RTC_YEAR);
lc640_write_int(ADR_EE_BAT_C_NOM[0],0);
lc640_write_int(ADR_EE_BAT_RESURS[0],0);

lc640_write_int(ADR_EE_BAT_IS_ON[1],bisOFF);
lc640_write_int(ADR_EE_BAT_DAY_OF_ON[1],RTC_DAY);
lc640_write_int(ADR_EE_BAT_MONTH_OF_ON[1],RTC_MONTH);
lc640_write_int(ADR_EE_BAT_YEAR_OF_ON[1],RTC_YEAR);
lc640_write_int(ADR_EE_BAT_C_NOM[1],0);
lc640_write_int(ADR_EE_BAT_RESURS[1],0);


lc640_write_int(EE_SPEED_CHRG_VOLT,2400);
lc640_write_int(EE_SPEED_CHRG_CURR,20);
lc640_write_int(EE_SPEED_CHRG_TIME,1);
lc640_write_int(EE_SPEED_CHRG_AVT_EN,0);
lc640_write_int(EE_SPEED_CHRG_BLOCK_SRC,0);
lc640_write_int(EE_SPEED_CHRG_BLOCK_LOG,0);
lc640_write_int(EE_SPEED_CHRG_D_U,40);
lc640_write_int(EE_U_OUT_KONTR_MAX,1310);
lc640_write_int(EE_U_OUT_KONTR_MIN,1100);

lc640_write_int(EE_SNTP_ENABLE,1);
lc640_write_int(EE_SNTP_GMT,7);

lc640_write_int(EE_ETH_IS_ON,1);
lc640_write_int(EE_ETH_DHCP_ON,0);
lc640_write_int(EE_ETH_IP_1,192);
lc640_write_int(EE_ETH_IP_2,168);
lc640_write_int(EE_ETH_IP_3,1);
lc640_write_int(EE_ETH_IP_4,251);
#ifdef UKU_KONTUR
lc640_write_int(EE_ETH_IP_4,230);
#endif
lc640_write_int(EE_ETH_MASK_1,255);
lc640_write_int(EE_ETH_MASK_2,255);
lc640_write_int(EE_ETH_MASK_3,255);
lc640_write_int(EE_ETH_MASK_4,0);
lc640_write_int(EE_ETH_GW_1,192);
lc640_write_int(EE_ETH_GW_2,168);
lc640_write_int(EE_ETH_GW_3,1);
lc640_write_int(EE_ETH_GW_4,254);
lc640_write_int(EE_ETH_SNMP_PORT_READ,161);
lc640_write_int(EE_ETH_SNMP_PORT_WRITE,162);
lc640_write_int(EE_COMMUNITY,'1');
lc640_write_int(EE_COMMUNITY+2,'2');
lc640_write_int(EE_COMMUNITY+4,'3');
lc640_write_int(EE_COMMUNITY+6,0);
lc640_write_int(EE_COMMUNITY+8,0);
lc640_write_int(EE_ETH_TRAP1_IP_1,255);
lc640_write_int(EE_ETH_TRAP1_IP_2,255);
lc640_write_int(EE_ETH_TRAP1_IP_3,255);
lc640_write_int(EE_ETH_TRAP1_IP_4,255);
lc640_write_int(EE_ETH_TRAP2_IP_1,255);
lc640_write_int(EE_ETH_TRAP2_IP_2,255);
lc640_write_int(EE_ETH_TRAP2_IP_3,255);
lc640_write_int(EE_ETH_TRAP2_IP_4,255);
lc640_write_int(EE_ETH_TRAP3_IP_1,255);
lc640_write_int(EE_ETH_TRAP3_IP_2,255);
lc640_write_int(EE_ETH_TRAP3_IP_3,255);
lc640_write_int(EE_ETH_TRAP3_IP_4,255);
lc640_write_int(EE_ETH_TRAP4_IP_1,255);
lc640_write_int(EE_ETH_TRAP4_IP_2,255);
lc640_write_int(EE_ETH_TRAP4_IP_3,255);
lc640_write_int(EE_ETH_TRAP4_IP_4,255);
lc640_write_int(EE_ETH_TRAP5_IP_1,255);
lc640_write_int(EE_ETH_TRAP5_IP_2,255);
lc640_write_int(EE_ETH_TRAP5_IP_3,255);
lc640_write_int(EE_ETH_TRAP5_IP_4,255);

lc640_write_int(EE_PWM_START,600);
}

//-----------------------------------------------
void bitmap_hndl(void)
{
short x,ii,i;
unsigned int ptr_bitmap;
//static char ptr_cnt,ptr_cnt1,ptr_cnt2,ptr_cnt3,ptr_cnt4;

for(ii=0;ii<488;ii++)
	{
	lcd_bitmap[ii]=0x00;
	}


	{
	for(i=0;i<4;i++)
		{
		ptr_bitmap=122*(unsigned)i;
		for(x=(20*i);x<((20*i)+20);x++)
	 		{
			lcd_bitmap[ptr_bitmap++]=caracter[(unsigned)lcd_buffer[x]*6];
			lcd_bitmap[ptr_bitmap++]=caracter[((unsigned)lcd_buffer[x]*6)+1];
			lcd_bitmap[ptr_bitmap++]=caracter[((unsigned)lcd_buffer[x]*6)+2];
			lcd_bitmap[ptr_bitmap++]=caracter[((unsigned)lcd_buffer[x]*6)+3];
			lcd_bitmap[ptr_bitmap++]=caracter[((unsigned)lcd_buffer[x]*6)+4];
			lcd_bitmap[ptr_bitmap++]=caracter[((unsigned)lcd_buffer[x]*6)+5];
			} 
		}
	}	
}

//-----------------------------------------------
void ind_hndl(void)	
{
//const char* ptr;
const char* ptrs[90];		//oleg_start auei 60
const char* sub_ptrs[250];	//oleg_start auei 50
static char sub_cnt/*,sub_cnt1*/;
/*char i,sub_cnt_max;*/
//char ii_;				  
static char ii_cnt,cnt_ind_bat;

if(ind==iDeb)
     {
     if(sub_ind==0)
     	{


		bgnd_par("*0000*000000*       ",
     	         "                    ",
     	         "                    ",
     	         "      ********      ");

		int2lcdyx(SOFT_VERSION,0,4,0);
		long2lcdyx_mmm(BUILD,0,11,0);
	
//		int2lcdyx(numOfForvardBps_minCnt,1,5,0);
//		int2lcdyx(numOfForvardBps_hourCnt,1,10,0);
//		int2lcdyx(numOfForvardBps,1,15,0);
	
//		int2lcdyx(numOfForvardBps_minCnt,2,4,0);
//		int2lcdyx(numOfForvardBps_hourCnt,2,9,0);
//		int2lcdyx(cntrl_stat,2,19,0);

      

     	}     

    	else if(sub_ind==1) 
     	{
     	bgnd_par("АЦП                 ",
     	         "                    ",
     	         "                    ",
     	         "                    ");

		int2lcdyx(adc_plazma[0],0,6,0);
		int2lcdyx(adc_ch,0,10,0);
		int2lcdyx(adc_ch_cnt,0,14,0);
		int2lcdyx(ADC_RDATA(ADC0),0,19,0);
		
		int2lcdyx(adc_buff[0][10],1,4,0);
		int2lcdyx(adc_buff[1][10],1,9,0);
		int2lcdyx(adc_buff[2][10],1,14,0);
		int2lcdyx(adc_buff[3][10],1,19,0);
		

			
			
 		}

 

    else if(sub_ind==2)
     	{
     	bgnd_par(	"АЦП                 ",
     		    	"                    ",
     		    	"                    ",
     		    	"                    ");


		int2lcdyx(adc_buff_[0],0,4,0);
		int2lcdyx(adc_buff_[1],1,4,0);
		int2lcdyx(adc_buff_[2],2,4,0);
		int2lcdyx(adc_buff_[3],3,4,0);
		int2lcdyx(adc_buff_[4],0,9,0);
		int2lcdyx(adc_buff_[5],1,9,0);
		int2lcdyx(adc_buff_[6],2,9,0);
		int2lcdyx(adc_buff_[7],3,9,0);
		int2lcdyx(adc_buff_[8],0,14,0);
		int2lcdyx(adc_buff_[9],1,14,0);
		int2lcdyx(adc_buff_[10],2,14,0);
		int2lcdyx(adc_buff_[11],3,14,0);
		int2lcdyx(adc_buff_[12],0,19,0);
		int2lcdyx(adc_buff_[13],1,19,0);
		int2lcdyx(adc_buff_[14],2,19,0);
		int2lcdyx(adc_buff_[15],3,19,0);
		} 
		
    else if(sub_ind==3)
     	{
     	bgnd_par(	"M                   ",
     		    	"                    ",
     		    	"                    ",
     		    	"                    ");


		int2lcdyx(modbus_plazma,0,4,0);
		//int2lcdyx(modbus_tx_counter,1,4,0);
		int2lcdyx(modbus_plazma1,2,4,0);
		int2lcdyx(modbus_plazma2,3,4,0);
		
		int2lcdyx(modbus_tx_wr_index,0,9,0);
		int2lcdyx(modbus_tx_rd_index,1,9,0);
		
		int2lcdyx(modbus_plazma3,0,19,0);

		} 	
	else if(sub_ind==4)
     	{
     	bgnd_par(	"MB                  ",
     		    	"                    ",
     		    	"                    ",
     		    	"                    ");


		int2lcdyx(modbus_big_buffer[345],0,5,0);
		//int2lcdyx(*(reg_func4[690]),0,11,0);
		//int2lcdyx(*(reg_func4[691]),0,16,0);

		int2lcdyx(modbus_big_buffer[717],1,5,0);
		//int2lcdyx(*(reg_func4[1434]),1,11,0);
		//int2lcdyx(*(reg_func4[1435]),1,16,0);

		} 
		
	else if(sub_ind==5)
     	{
     	bgnd_par(	"7705                ",
     		    	"                    ",
     		    	"                    ",
     		    	"                    ");


		int2lcdyx(ad7705_buff_[0],1,6,0);
		int2lcdyx(ad7705_buff_[1],2,6,0);	

		} 
	else if(sub_ind==6)
     	{
     	bgnd_par(	"CAN                 ",
     		    	"                    ",
     		    	"                    ",
     		    	"                    ");


		int2lcdyx(can_transmit_error_number_get(CAN0),1,6,0);
		//int2lcdyx(ad7705_buff_[1],2,6,0);	

		} 		

	else if(sub_ind==7)
     	{
     	bgnd_par(	"25LC640             ",
     		    	"                    ",
     		    	"                    ",
     		    	"                    ");

		int2lcdyx(sub_ind1,0,15,0);

		int2lcdyx(lc640_read(3),1,3,0);
		int2lcdyx(lc640_read(4),1,7,0);
		int2lcdyx(lc640_read(5),1,11,0);
		int2lcdyx(lc640_read(6),1,15,0);
			
		int2lcdyx(lc640_read_int(3),2,3,0);
		int2lcdyx(lc640_read_int(4),3,7,0);				

		} 	
		
	}

else if(ind==iMn_220_IPS_TERMOKOMPENSAT)
	{
	ptrs[0]	=	"                    ";

	if((NUMBAT>5)||(NUMBAT<0))NUMBAT=0;
	if((NUMIST>50)||(NUMIST<0))NUMIST=0;
	if((SMART_SPC!=0)&&(SMART_SPC!=1))SMART_SPC=0;
	if((num_rki>1)/*||(num_rki<0)*/) num_rki=0;
	if((num_net_in>3)/*||(num_rki<0)*/) num_net_in=0;
	if(num_of_wrks_bps)	
		{
		ptrs[0]	=	"  В работе    rист. ";
		}
	else if(!((bat[0]._av)&0x01))
		{
		ptrs[0]	=	" Работа от батарей  ";
		}

	 
    // i=0;
 	if(NUMBAT>3)NUMBAT=0;
 	//ptrs[1]="Uбz=   ]В Iбz=    @А";
	ptrs[1]=													"Uвыпр   ]В Iвыпр  @А";	
	ptrs[2]=													"                    "/*"Uшины   #В Iбат   $А"*/;
	if(NUMBAT>1)	ptrs[2]=										"Uшины   #В IбZ    $А";
    ptrs[3]=													" 0%:0^:0& 0z/w  /0{ ";	  
	ptrs[4]=													"     Tб    ?°C      ";
    
	if(NUMBAT==1)	ptrs[5]=									" Батарея            ";
	else 			ptrs[5]=									" Батарея N1         ";

	ptrs[6]=													" Батарея N2         ";
																
	ptrs[5+NUMBAT]=  											" БПС N1             ";
	ptrs[6+NUMBAT]=  											" БПС N2             ";
	ptrs[7+NUMBAT]=  											" БПС N3             ";
	ptrs[8+NUMBAT]=  											" БПС N4             ";
	ptrs[9+NUMBAT]= 											" БПС N5             ";
	ptrs[10+NUMBAT]= 											" БПС N6             ";
	ptrs[11+NUMBAT]= 											" БПС N7             ";
	ptrs[12+NUMBAT]= 											" БПС N8             ";
	ptrs[13+NUMBAT]= 											" БПС N9             ";
	ptrs[14+NUMBAT]= 											" БПС N10            ";
	ptrs[15+NUMBAT]= 											" БПС N11            ";
	ptrs[16+NUMBAT]= 											" БПС N12            ";
	ptrs[17+NUMBAT]= 											" БПС N13            ";
	ptrs[18+NUMBAT]= 											" БПС N14            ";
	ptrs[19+NUMBAT]= 											" БПС N15            ";
	ptrs[20+NUMBAT]= 											" БПС N16            ";
	ptrs[21+NUMBAT]= 											" БПС N17            ";
	ptrs[22+NUMBAT]= 											" БПС N18            ";
	ptrs[23+NUMBAT]=  											" БПС N19            ";
	ptrs[24+NUMBAT]=  											" БПС N20            ";
	ptrs[25+NUMBAT]=  											" БПС N21            ";
	ptrs[26+NUMBAT]=  											" БПС N22            ";
	ptrs[27+NUMBAT]= 											" БПС N23            ";
	ptrs[28+NUMBAT]= 											" БПС N24            ";
	ptrs[29+NUMBAT]= 											" БПС N25            ";
	ptrs[30+NUMBAT]= 											" БПС N26            ";
	ptrs[31+NUMBAT]= 											" БПС N27            ";
	ptrs[32+NUMBAT]= 											" БПС N28            ";
	ptrs[33+NUMBAT]= 											" БПС N29            ";
	ptrs[34+NUMBAT]= 											" БПС N30            ";
	ptrs[35+NUMBAT]= 											" БПС N31            ";
	ptrs[36+NUMBAT]= 											" БПС N32            ";


	ptrs[5+NUMIST+NUMBAT]= 											" Сеть               ";
    
	ptrs[6+NUMIST+NUMBAT]= 											" Сетевые вводы      "; 
	ptrs[6+NUMIST+(num_net_in!=0)+NUMBAT]=							" Контроль изоляции  "; 
	ptrs[6+NUMIST+(num_net_in!=0)+(num_rki!=0)+NUMBAT]= 			" Внешние датчики    ";
	//o_12_s
	ptrs[6+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT]= " Модуль LVBD        ";

	ptrs[6+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= " Ускоренный заряд   ";
	if((sp_ch_stat!=scsOFF)&&(bFL))
	ptrs[6+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= "                    "; 
	//ptrs[7+NUMIST/*+NUMBAT+NUMINV*/+(NUMEXT!=0)]= 	" Спецфункции    	 ";
	ptrs[7+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= " Выравнивающий заряд";
	if(((hv_vz_stat!=hvsOFF)||(spc_stat==spcVZ))&&(bFL))	
	ptrs[7+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)+NUMBAT+NUMLVBD]= "                    ";
	if(SMART_SPC)
		{
		ptrs[8+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= " Уравнительный заряд";
		ptrs[9+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= "с ручным отключением";
		ptrs[10+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]=" нагрузки   включить";
		if((vz1_stat!=vz1sOFF))
			{
			//ptrs[8+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)]="                    ";
			//ptrs[9+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)]="                    ";
			if(bFL)	ptrs[10+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)+NUMBAT+NUMLVBD]=" нагрузки  выключить";
			else   	ptrs[10+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)+NUMBAT+NUMLVBD]=" нагрузки           ";
			}
		ptrs[11+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= 	" Формовочный заряд  ";
		ptrs[12+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= 	"с ручным отключением";
		ptrs[13+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+NUMBAT+NUMLVBD]= 	" нагрузки   включить";
		if((vz2_stat!=vz2sOFF)/*&&(bFL)*/)
			{
			//ptrs[11+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)]="                    ";
			//ptrs[12+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)]="                    ";
			if(bFL)	ptrs[13+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)+1+NUMLVBD]=" нагрузки  выключить";
			else   	ptrs[13+NUMIST+(NUMEXT!=0)+(num_net_in!=0)+(num_rki!=0)+1+NUMLVBD]=" нагрузки           ";
			}
		}
	ptrs[8+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]= 	" Установки          "; 
	ptrs[9+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]= 	" Журнал событий     "; 
	ptrs[10+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]= 	" Выход              "; 
	//ptrs[11+NUMIST/*+NUMBAT+NUMINV*/+(NUMEXT!=0)]= 	" Журнал батареи     "; 
	//ptrs[12+NUMIST+NUMBAT+/*NUMINV+*/(NUMEXT!=0)]= 	" Журнал батареи N2  "; 
	ptrs[11+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]=	" Тест               ";
	ptrs[12+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]=	" Таблица источников ";
	ptrs[13+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]=	" Версия ПО          ";
	ptrs[14+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]=	" Специнформация     ";
	ptrs[15+NUMIST+(num_net_in!=0)+(num_rki!=0)+(NUMEXT!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD]=	" Контроль емкости   ";
	//o_12_e
	if(sub_ind==0)index_set=0;
	else if((index_set-sub_ind)>2)index_set=sub_ind+2;
	else if(sub_ind>index_set)index_set=sub_ind;

	if(sub_cnt<5)bgnd_par(ptrs[0],ptrs[index_set+1],ptrs[index_set+2],ptrs[index_set+3]);
	else bgnd_par(sub_ptrs[sub_cnt-5],ptrs[index_set+1],ptrs[index_set+2],ptrs[index_set+3]);
	//	bgnd_par("                    ","                    ","                    ","                    ");

	if((ii_cnt<=80)||((spc_stat!=spcVZ)&&(spc_stat!=spcKE))) 
		{
	//if((ii_!=139)&&(/*(src_state[0]==ssWRK)||(src_state[1]==ssWRK)||(src_state[2]==ssWRK))*/num_of_wrks_bps!=0))
	//		{
		
		if((sub_cnt<5)&&(num_of_wrks_bps!=0))int2lcdyx(num_of_wrks_bps,0,14,0);

          //}
     	}

//	if((AUSW_MAIN==22063)||(AUSW_MAIN==22023)||(AUSW_MAIN==22043))
		//{
		//int2lcd(load_U/10,'#',0);
 		//int2lcd(load_I/10,'$',0);
	//	}
	//else 
		//{
		//int2lcd(load_U/10,'#',0);
 		//int2lcd(load_I,'$',1);
		//}

	if(bps_U<1000)	int2lcd(bps_U,']',1);
	else  			int2lcd(bps_U/10,']',0);
	if(bps_I<100)	int2lcd(bps_I,'@',1);
	else  			int2lcd(bps_I/10,'@',0);
	if(out_U<1000)	int2lcd(out_U,'#',1);
	else  			int2lcd(out_U/10,'#',0);
 	
	int2lcd(RTC_HOUR,'%',0);
	int2lcd(RTC_MIN,'^',0);
	int2lcd(RTC_SEC,'&',0);
	int2lcd(RTC_DAY,'z',0);   //oleg_start заменил < на z
	int2lcd(RTC_YEAR,'{',0); 
	sub_bgnd(sm_mont[RTC_MONTH],'w',0);  //oleg_start заменил > на w


 	if(bFL2)
 	     {
 	     lcd_buffer[find(':')]=' ';
 	     lcd_buffer[find(':')]=' ';
 	     lcd_buffer[find(':')]=' ';
 	     }

	if((index_set)&&(sub_ind>1))
	     {
	     if(index_set==sub_ind)lcd_buffer[60]=1;
	     else if((index_set-sub_ind)==1)lcd_buffer[40]=1;
	     else if((index_set-sub_ind)==2)lcd_buffer[20]=1;
	     }	
		
	cnt_ind_bat++;
	if(cnt_ind_bat>=(NUMBAT*20)) cnt_ind_bat=0;
	   
	//if((AUSW_MAIN==22063)||(AUSW_MAIN==22023)||(AUSW_MAIN==22043)||(AUSW_MAIN==22011))
		//{
		//sub_bgnd("Iб      @А Tб    ?°C",'z',-2);
		int2lcd((cnt_ind_bat/20)+1/*+(!(BAT_IS_ON[0]==bisON))*/,'Z',0);
		//int2lcd((cnt_ind_bat/20)+1+(!(BAT_IS_ON[0]==bisON)),'z',0);
		if(bIBAT_SMKLBR[cnt_ind_bat/20])sub_bgnd("КЛБР. ",'$',-3);
		else if(Ib_ips_termokompensat[cnt_ind_bat/20]<100)int2lcd_mmm(Ib_ips_termokompensat[cnt_ind_bat/20],'$',2);
		else int2lcd_mmm(Ib_ips_termokompensat[cnt_ind_bat/20]/10,'$',1);
		if(ND_EXT[0]==1) sub_bgnd("неиспр.",'?',-2);
		int2lcd_mmm(t_ext[0],'?',0);
		//}



	//if(NUMBAT==0)sub_bgnd(" Работа без батарей ",'z',-2);
	//else
		//{
		//int2lcd((cnt_ind_bat/20)+1+(!(BAT_IS_ON[0]==bisON)),'z',0);
		//int2lcd((cnt_ind_bat/20)+1+(!(BAT_IS_ON[0]==bisON)),'z',0);
		//if((NUMBAT==1)&&(!(BAT_IS_ON[0]==bisON)))
			//{
			//int2lcd(bat[1]._Ub/10,']',0);
			//if((mess_find_unvol(MESS2IND_HNDL))&&(mess_data[0]==PARAM_SAMOKALIBR)) sub_bgnd("КЛБР. ",'@',-4);
			//else int2lcd_mmm(bat[1]._Ib,'@',2);
			//}
		//else
			//{
			//int2lcd(bat[cnt_ind_bat/20]._Ub/10,']',0);
			//if((mess_find_unvol(MESS2IND_HNDL))&&(mess_data[0]==PARAM_SAMOKALIBR)) sub_bgnd("КЛБР. ",'@',-4);
		///	else int2lcd_mmm(bat[cnt_ind_bat/20]._Ib,'@',2);
		//	}		}

	if(spc_stat==spcVZ)
		{
		int2lcd(vz_cnt_s_/60,'x',0);
		int2lcd(vz_cnt_h_,'X',0); 	
		}
	else if(hv_vz_stat!=hvsOFF)
		{
		int2lcd((short)((hv_vz_up_cnt/60L)%60L),'x',0);
		int2lcd((short)((hv_vz_up_cnt/60L)/60L),'X',0); 
		}
	else if(sp_ch_stat==scsWRK)
		{
		int2lcd((short)((hv_vz_up_cnt/60L)%60L),'x',0);
		int2lcd((short)((hv_vz_up_cnt/60L)/60L),'X',0); 
		}
	else if(vz1_stat==vz1sWRK)
		{
		int2lcd((short)((vz1_up_cnt/60L)%60L),'x',0);
		int2lcd((short)((vz1_up_cnt/60L)/60L),'X',0); 
		}
	else if((vz2_stat==vz2sWRK1)||(vz2_stat==vz2sWRK2))
		{
		int2lcd((short)((vz2_up_cnt/60L)%60L),'x',0);
		int2lcd((short)((vz2_up_cnt/60L)/60L),'X',0); 
		}
	//int2lcdyx(uavt_set_stat,0,19,0);
	//int2lcdyx(plazma_ad7705,0,4,0);
	//int2lcdyx(plazma_25,0,14,0);
	
	//int2lcdyx(ad7705_buff_[0],1,6,0);
	//int2lcdyx(ad7705_buff_[1],2,6,0);
	
	//int2lcdyx(rtc_counter_get(),2,6,0);
	//int2lcdyx(bkp_data_read(BKP_DATA_1),2,13,0);
	//int2lcdyx(bkp_data_read(BKP_DATA_0),2,19,0);
	//int2lcdyx(can_rx_plazma,2,19,0);
	//int2lcdyx(inter_bus_can_plazma,2,10,0);
/*	int2lcdyx(ica_u_necc+20,0,19,0);*/
	
	//int2lcdyx(main_kb_cnt,2,3,0);
/*	int2lcdyx(plazma1000[0],3,3,0);
	int2lcdyx(plazma1000[1],3,8,0);*/
	//int2lcdyx(plazma1000[2],3,13,0);
	//int2lcdyx(plazma1000[3],3,18,0);
/*	int2lcdyx(plazma1000[4],2,8,0);
	int2lcdyx(plazma1000[5],2,13,0);
	int2lcdyx(plazma1000[6],2,18,0);
	int2lcdyx(plazma1000[7],1,18,0);*/
 /*
	int2lcdyx(sk_stat[0],0,0,0);
	int2lcdyx(sk_stat[1],0,1,0);
	
	int2lcdyx(sp_ch_stat_old,0,5,0);
	int2lcdyx(sp_ch_stat_cnt,0,8,0);
	int2lcdyx((short)sp_ch_wrk_cnt,0,14,0);
	
	
	int2lcdyx(cntrl_stat_new,2,3,0); */	
/*	int2lcdyx(plazma_uart1,0,19,0);
	int2lcdyx(rx_wr_index1,0,15,0);
	int2lcdyx(ica_your_current,0,12,0);
	int2lcdyx(plazma_ica1,0,3,0);
	int2lcdyx(plazma_ica2,0,8,0);*/	
/*			
	int2lcdyx(cnt_net_drv,0,15,0);  */

	//int2lcdyx(NUMBAT,0,1,0);
	//int2lcdyx(kb_cnt_2lev,0,8,0);
	//int2lcdyx(sub_ind,0,4,0); 
	//int2lcdyx(index_set,0,10,0);  
	/*int2lcdyx(lc640_read_int(EE_ETH_IS_ON),0,5,0);
	int2lcdyx(LPC_SC->RSID,0,10,0); 	 */
	//int2lcdyx(bns_state_cnt,0,3,0);	 
	//int2lcdyx(bns_state,0,19,0);
	

	}

else if(ind==iNET_IN)
	{
	if(no_net_in==NO_NET_IN)
		{
		bgnd_par(		"   СВЯЗЬ С БЛОКОМ   ",
					"   СЕТЕВЫЕ ВВОДЫ    ",
					"    ОТСУТСТВУЕТ     ",
					"                    "); 					
	
		}
	else
		{
		ptrs[0]=					" U фазы А         qВ";
		ptrs[1]=					" U фазы В         wВ";
		ptrs[2]=					" U фазы С         eВ";
		ptrs[3]=					" I фазы А         rА";
		ptrs[4]=					" I фазы В         tА";
		ptrs[5]=					" I фазы С         yА";
		ptrs[6]=					"P акт.фазы А     uВт";
		ptrs[7]=					"P акт.фазы В     iВт";
		ptrs[8]=					"P акт.фазы С     oВт";
		ptrs[9]=					"P полн.фазы А    pВА";
		ptrs[10]=					"P полн.фазы В    aВА";
		ptrs[11]=					"P полн.фазы С    sВА";
		ptrs[12]=					"   частота     dГц  ";
		ptrs[13]=					" U фазы А         fВ";
		ptrs[14]=					" U фазы В         gВ";
		ptrs[15]=					" U фазы С         hВ";
		ptrs[16]=					" I фазы А         jА";
		ptrs[17]=					" I фазы В         kА";
		ptrs[18]=					" I фазы С         lА";
		ptrs[19]=					"P акт.фазы А     zВт";
		ptrs[20]=					"P акт.фазы В     xВт";
		ptrs[21]=					"P акт.фазы С     cВт";
		ptrs[22]=					"P полн.фазы А    vВА";
		ptrs[23]=					"P полн.фазы В    bВА";
		ptrs[24]=					"P полн.фазы С    nВА";
		ptrs[25]=					"   частота     mГц  ";




	index_set=sub_ind;
	
	bgnd_par(			"   СЕТЕВОЙ ВВОД !   ",
					ptrs[index_set],
					ptrs[index_set+1],
					ptrs[index_set+2]);
	
	if(sub_ind>11) int2lcd(2,'!',0);
	else int2lcd(1,'!',0);

	int2lcd(net_in_u1_a/10,'q',0);
	int2lcd(net_in_u1_b/10,'w',0);
	int2lcd(net_in_u1_c/10,'e',0);
	int2lcd(net_in_i1_a,'r',2);
	int2lcd(net_in_i1_b,'t',2);
	int2lcd(net_in_i1_c,'y',2);
	int2lcd_mmm(net_in_p1_a,'u',0);
	int2lcd_mmm(net_in_p1_b,'i',0);
	int2lcd_mmm(net_in_p1_c,'o',0);
	int2lcd_mmm(net_in_s1_a,'p',0);
	int2lcd_mmm(net_in_s1_b,'a',0);
	int2lcd_mmm(net_in_s1_c,'s',0);
	int2lcd(net_in_f1,'d',1);
	int2lcd(net_in_u2_a/10,'f',0);
	int2lcd(net_in_u2_b/10,'g',0);
	int2lcd(net_in_u2_c/10,'h',0);
	int2lcd(net_in_i2_a,'j',2);
	int2lcd(net_in_i2_b,'k',2);
	int2lcd(net_in_i2_c,'l',2);
	int2lcd_mmm(net_in_p2_a,'z',0);
	int2lcd_mmm(net_in_p2_b,'x',0);
	int2lcd_mmm(net_in_p2_c,'c',0);
	int2lcd_mmm(net_in_s2_a,'v',0);
	int2lcd_mmm(net_in_s2_b,'b',0);
	int2lcd_mmm(net_in_s2_c,'n',0);
	int2lcd_mmm(net_in_f2,'m',1);
	}
}

else if(ind==iNet3)
	{
	ptrs[0]=  		" UфA           !В   ";
	ptrs[1]=  		" UфB           @В   ";
	ptrs[2]=  	    " UфC           #В   ";
	ptrs[3]=  	    " f   =     ]Гц      ";           
	ptrs[4]=  		" Выход              ";


	bgnd_par(		"        СЕТЬ        ",
					ptrs[index_set],
					ptrs[index_set+1],
					ptrs[index_set+2]);

	if(sub_ind-index_set>2)index_set=sub_ind-2;
	else if (sub_ind<index_set)index_set=sub_ind;
	pointer_set(1);

	int2lcd(net_Ua,'!',0);
	int2lcd(net_Ub,'@',0);
	int2lcd(net_Uc,'#',0);
	#ifdef UKU_220_IPS_TERMOKOMPENSAT
	int2lcd(net_F3,']',1);
	#else
	int2lcd(net_F,']',1);
	#endif

 //temp_SL=(signed long)net_buff_;
//temp_SL*=Kunet;    
//int2lcdyx(net_buff_,0,4,0);
//int2lcdyx(Kunet,0,9,0);
                  	      	   	    		
     }

else if(ind==iNet3LIN)
	{
	ptrs[0]=  		" UAB           !В   ";
	ptrs[1]=  		" UBC           @В   ";
	ptrs[2]=  	    " UCB           #В   ";
	ptrs[3]=  	    " f   =     ]Гц      ";           
	ptrs[4]=  		" Выход              ";


	bgnd_par(		"        СЕТЬ        ",
					ptrs[index_set],
					ptrs[index_set+1],
					ptrs[index_set+2]);

	if(sub_ind-index_set>2)index_set=sub_ind-2;
	else if (sub_ind<index_set)index_set=sub_ind;
	pointer_set(1);

	int2lcd(net_Ua,'!',0);
	int2lcd(net_Ub,'@',0);
	int2lcd(net_Uc,'#',0);
	#ifdef UKU_220_IPS_TERMOKOMPENSAT
	int2lcd(net_F3,']',1);
	#else
	int2lcd(net_F,']',1);
	#endif

 //temp_SL=(signed long)net_buff_;
//temp_SL*=Kunet;    
//int2lcdyx(net_buff_,0,4,0);
//int2lcdyx(Kunet,0,9,0);
                  	      	   	    		
     }

else if(ind==iNetEM)
	{


	ptrs[0]=  		" U             [В   ";
    	ptrs[1]=  		" f             ]Гц  ";
    	ptrs[2]=  	    	" Pтекущ.       #Вт  ";
	ptrs[3]=  	    	" Pсумм.        $кВтч";           
	ptrs[4]=  		" Выход              ";


	bgnd_par(		"        СЕТЬ        ",
					ptrs[index_set],
					ptrs[index_set+1],
					ptrs[index_set+2]);

	if(sub_ind-index_set>2)index_set=sub_ind-2;
	else if (sub_ind<index_set)index_set=sub_ind;
	pointer_set(1);

     int2lcd(net_U,'[',0);
     int2lcd(net_F,']',1);
     long2lcd_mmm(power_summary/10,'$',1);
     int2lcd(power_current,'#',0);

 //temp_SL=(signed long)net_buff_;
//temp_SL*=Kunet;    
//int2lcdyx(net_buff_,0,4,0);
                  	      	   	    		
     }
	
else if(ind==iBps_elteh)
	{
	const char* ptr[9];
 
	simax=8;

	ptr[1]=			" Uист =        (В   ";
	ptr[2]=			" Iист =        [A   ";
	ptr[3]=			" tист =        ]°С  ";
	ptr[4]=			" Наработка          ";
	ptr[5]=			" вентилятора      >ч";
	ptr[6]=			" Сброс наработки    ";
	ptr[7]=			" Сброс аварий       ";
	ptr[8]=			sm_exit;

	if(bps[sub_ind1]._state==bsWRK)
		{
		ptr[0]=		"      в работе      ";
		if((bps[sub_ind1]._flags_tm&0x08)&&(bFL2))
		ptr[0]=		"  СИЛЬНЫЙ НАГРЕВ!!! ";	      
		}
 	 else if(bps[sub_ind1]._state==bsRDY)
	 	{
		ptr[0]=		"      в резерве     ";	
		}

 	 else if(bps[sub_ind1]._state==bsBL)
	 	{
		ptr[0]=		" заблокирован извне ";	
		}

	 else if(bps[sub_ind1]._state==bsAPV)
	 	{
		ptr[0]=		"    Работает АПВ    ";
		}
	 
	 else if(bps[sub_ind1]._state==bsAV)
	 	{
		if(bps[sub_ind1]._av&(1<<0))
		ptr[0]=		" Авария - перегрев! ";
		else if(bps[sub_ind1]._av&(1<<1))
		ptr[0]=		"Авария - завыш.Uвых!";
		else if(bps[sub_ind1]._av&(1<<2))	 
		ptr[0]=		"Авария - заниж.Uвых!";
		else if(bps[sub_ind1]._av&(1<<3))
			{
			ptr[0]=	"  Авария - потеряна ";
			ptr[1]=	"      связь!!!      ";
			ptr[2]=	"                    ";
			simax=0;
			}
		}

	 else if(bps[sub_ind1]._state==bsOFF_AV_NET)
	 	{
		ptr[0]=		"      ВЫКЛЮЧЕН      ";
		ptr[1]=		"     Отсутствует    ";
		ptr[2]=		" первичное питание! ";
		simax=0;
		}

	bgnd_par(			"        БПС N&       ",
					ptr[index_set],
					ptr[index_set+1],
					ptr[index_set+2]);

	if(sub_ind-index_set>2)index_set=sub_ind-2;
	else if (sub_ind<index_set)index_set=sub_ind;

	if(sub_ind>=6)	pointer_set(1);


		

	int2lcd(sub_ind1+1,'&',0);
	int2lcd(bps[sub_ind1]._Uii,'(',1);
    int2lcd(bps[sub_ind1]._Ii,'[',1);  
   	int2lcd_mmm(bps[sub_ind1]._Ti,']',0); 
	int2lcd(bps[sub_ind1]._vent_resurs,'>',0);
   			 
     //char2lcdhxy(bps[sub_ind1]._state,0x32);
    
    //	int2lcdyx(sub_ind,0,2,0);
	//int2lcdyx(index_set,0,4,0);
	//int2lcdyx(u_necc,0,4,0);
	//int2lcdyx(cnt_net_drv,0,19,0);	
     }
	else if(ind==iTst_220_IPS_TERMOKOMPENSAT)
	{
	ptrs[0]=						" Реле аварии        ";
    ptrs[1]=						" сети              !";
    ptrs[2]=						" Реле аварии        ";
    ptrs[3]=						" БПСов             #";
    ptrs[4]=						" Реле аварии        ";
    ptrs[5]=						" батарей           @";
	ptrs[6]=						" Реле дополнительное";
	ptrs[7]=						"                   %";
	ptrs[8]=						" БПС N1             ";
    ptrs[9]=						" БПС N2             ";
	ptrs[10]=						" БПС N3             ";
	ptrs[11]=						" БПС N4             ";
	ptrs[12]=						" БПС N5             ";
	ptrs[13]=						" БПС N6             ";
	ptrs[14]=						" БПС N7             ";
	ptrs[15]=						" БПС N8             ";
	ptrs[16]=						" БПС N9             ";               
	ptrs[17]=						" БПС N10            ";
	ptrs[18]=						" БПС N11            ";
	ptrs[19]=						" БПС N12            ";
	ptrs[20]=						" БПС N13            ";
    ptrs[21]=						" БПС N14            ";
	ptrs[22]=						" БПС N15            ";
	ptrs[23]=						" БПС N16            ";
	ptrs[24]=						" БПС N17            ";
	ptrs[25]=						" БПС N18            ";
	ptrs[26]=						" БПС N19            ";
	ptrs[27]=						" БПС N20            ";
	ptrs[28]=						" БПС N21            ";               
	ptrs[29]=						" БПС N22            ";
	ptrs[30]=						" БПС N23            ";
	ptrs[31]=						" БПС N24            ";
	ptrs[32]=						" БПС N25            ";
    ptrs[33]=						" БПС N26            ";
	ptrs[34]=						" БПС N27            ";
	ptrs[35]=						" БПС N28            ";
	ptrs[36]=						" БПС N29            ";
	ptrs[37]=						" БПС N30            ";
	ptrs[38]=						" БПС N31            ";
	ptrs[39]=						" БПС N32            ";

		{
		ptrs[8+NUMIST]=				" Реле выносного     ";
    	ptrs[9+NUMIST]=				" блока N1          {";
		ptrs[10+NUMIST]=			" Реле выносного     ";
    	ptrs[11+NUMIST]=			" блока N2          }";
		ptrs[12+NUMIST]=			" Реле выносного     ";
    	ptrs[13+NUMIST]=			" блока N3          [";
		ptrs[14+NUMIST]=			" Реле выносного     ";
    	ptrs[15+NUMIST]=			" блока N4          ]";
		}							                
	ptrs[8+NUMIST + 8*(NUMBDR==1)]=	" Выход              ";
	ptrs[9+NUMIST + 8*(NUMBDR==1)]=	" Проверка WDT(внутр)";
	ptrs[10+NUMIST + 8*(NUMBDR==1)]=" Проверка WDT(внешн)";

	if((sub_ind-index_set)>2)index_set=sub_ind-2;
	else if(sub_ind<index_set)index_set=sub_ind;
	bgnd_par("        ТЕСТ        ",ptrs[index_set],ptrs[index_set+1],ptrs[index_set+2]);
	pointer_set(1);


	//int2lcd_mmm(bat[0]._Ib,'<',2);
	//int2lcd_mmm(bat[1]._Ib,'>',2);

	if(tst_state[0]==tst1) sub_bgnd("ВКЛ.",'!',-3);
	if(tst_state[0]==tst2) sub_bgnd("ВЫКЛ.",'!',-4);
	else sub_bgnd("РАБОЧ.",'!',-5);

	if(tst_state[1]==tst1) sub_bgnd("ВКЛ.",'@',-3);
	if(tst_state[1]==tst2) sub_bgnd("ВЫКЛ.",'@',-4);
	else sub_bgnd("РАБОЧ.",'@',-5);

	if(tst_state[2]==tst1) sub_bgnd("ВКЛ.",'#',-3);
	if(tst_state[2]==tst2) sub_bgnd("ВЫКЛ.",'#',-4);
	else sub_bgnd("РАБОЧ.",'#',-5);

	if(tst_state[3]==tst1) sub_bgnd("ВКЛ.",'%',-3);
	if(tst_state[3]==tst2) sub_bgnd("ВЫКЛ.",'%',-4);
	else sub_bgnd("РАБОЧ.",'%',-5);

	//if(tst_state[4]==tst1) sub_bgnd("ВКЛ.",'^',-3);
	//if(tst_state[4]==tst2) sub_bgnd("ВЫКЛ.",'^',-4);
	//else sub_bgnd("РАБОЧ.",'^',-5);

	//if(tst_state[7]==tst1) sub_bgnd("ВЫКЛ.",'(',-4);
	//else sub_bgnd("РАБОЧ.",'(',-5);

	//if(tst_state[8]==tst1) sub_bgnd("ВЫКЛ.",')',-4);
	//else sub_bgnd("РАБОЧ.",')',-5);

	if(tst_state[5]==tst1) sub_bgnd("ВКЛ.",'{',-3);
	if(tst_state[5]==tst2) sub_bgnd("ВЫКЛ.",'{',-4);
	else sub_bgnd("РАБОЧ.",'{',-5);

	if(tst_state[6]==tst1) sub_bgnd("ВКЛ.",'}',-3);
	if(tst_state[6]==tst2) sub_bgnd("ВЫКЛ.",'}',-4);
	else sub_bgnd("РАБОЧ.",'}',-5);
	
	if(tst_state[7]==tst1) sub_bgnd("ВКЛ.",'[',-3);
	if(tst_state[7]==tst2) sub_bgnd("ВЫКЛ.",'[',-4);
	else sub_bgnd("РАБОЧ.",'[',-5);
	
	if(tst_state[8]==tst1) sub_bgnd("ВКЛ.",']',-3);
	if(tst_state[8]==tst2) sub_bgnd("ВЫКЛ.",']',-4);
	else sub_bgnd("РАБОЧ.",']',-5);
				
	if(sub_ind==0)
		{
		if(tst_state[0]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_NET,1,5);
		else if(tst_state[0]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_NET,0,5);
		}
/*	else if(sub_ind==2)
		{
		if(tst_state[1]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_BAT,1,5);
		else if(tst_state[1]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_BAT,0,5);
		}*/
	else if(sub_ind==2)
		{
		if(tst_state[2]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_BPS,1,5);
		else if(tst_state[2]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_BPS,0,5);
		}

	else if(sub_ind==4)
		{
		if(tst_state[1]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_BAT,1,5);
		else if(tst_state[1]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_AV_BAT,0,5);
		}

	else if(sub_ind==6)
		{
		if(tst_state[3]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_EXT,1,5);
		else if(tst_state[3]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_EXT,0,5);
		}
/*	else if(sub_ind==7)
		{
		if(tst_state[4]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_SAMOKALIBR,1,5);
		else if(tst_state[4]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_SAMOKALIBR,0,5);
		}
	else if(sub_ind==9)
		{
		if(tst_state[7]==tst1)mess_send(MESS2BAT_HNDL,PARAM_BAT_MASK_OFF_AFTER_2SEC,(1<<0),10);

		}
	else if(sub_ind==10)
		{
		if(tst_state[8]==tst1)mess_send(MESS2BAT_HNDL,PARAM_BAT_MASK_OFF_AFTER_2SEC,(1<<1),10);

		}*/
	else if((sub_ind==(8+NUMIST))&&(NUMBDR==1))
		{
		if(tst_state[5]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR1,1,5);
		else if(tst_state[5]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR1,0,5);
		}
	else if((sub_ind==(10+NUMIST))&&(NUMBDR==1))
		{
		if(tst_state[6]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR2,1,5);
		else if(tst_state[6]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR2,0,5);
		}
	else if((sub_ind==(12+NUMIST))&&(NUMBDR==1))
		{
		if(tst_state[7]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR3,1,5);
		else if(tst_state[7]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR3,0,5);
		}
	else if((sub_ind==(14+NUMIST))&&(NUMBDR==1))
		{
		if(tst_state[8]==tst1)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR4,1,5);
		else if(tst_state[8]==tst2)mess_send(MESS2RELE_HNDL,PARAM_RELE_BDR4,0,5);
		}

/*	int2lcdyx(sub_ind,0,19,0);
	int2lcdyx(index_set,0,17,0);
	int2lcdyx(tst_state[5],0,15,0); */
	//int2lcdyx(bdr_transmit_stat,0,12,0); 
	}
	
else if(ind==iBps_list)
     {
     if(sub_ind==0)
     	{
     	bgnd_par(" N  L   U    I    t " ,
     	         " !  @    ^    $    #",
     	         " !  @    ^    $    #",
     	         " !  @    ^    $    #");
      

     	}     

    	else if(sub_ind==1) 
     	{
      	bgnd_par(" N  L   U    I   Uн " ,
     	         " !  @    ^    $    %",
     	         " !  @    ^    $    %",
     	         " !  @    ^    $    %");

		} 

	int2lcd(sub_ind1+1,'!',0);
	int2lcd(sub_ind1+2,'!',0);
	if(sub_ind1==NUMIST-2) sub_bgnd("Ш",'!',0);
	else int2lcd(sub_ind1+3,'!',0);

	int2lcd(bps[sub_ind1]._cnt,'@',0);
	int2lcd(bps[sub_ind1+1]._cnt,'@',0);
	if(sub_ind1==NUMIST-2)int2lcd(ibat_metr_cnt[0],'@',0);
	else int2lcd(bps[sub_ind1+2]._cnt,'@',0);		
		
	int2lcd(bps[sub_ind1]._Uii/10,'^',0);
	int2lcd(bps[sub_ind1+1]._Uii/10,'^',0);
	if(sub_ind1<NUMIST-2) int2lcd(bps[sub_ind1+2]._Uii/10,'^',0);
	else sub_bgnd(" ",'^',0);

     int2lcd(bps[sub_ind1]._Ii,'$',1); 
	int2lcd(bps[sub_ind1+1]._Ii,'$',1); 
	if(sub_ind1<NUMIST-2) int2lcd(bps[sub_ind1+2]._Ii,'$',1); 
	else int2lcd_mmm(Ib_ips_termokompensat[0],'$',2);

	int2lcd(bps[sub_ind1]._Uin/10,'%',0);
	int2lcd(bps[sub_ind1+1]._Uin/10,'%',0);
	if(sub_ind1<NUMIST-2) int2lcd(bps[sub_ind1+2]._Uin/10,'%',0);
	else sub_bgnd(" ",'%',0);

	int2lcd(bps[sub_ind1]._Ti,'#',0);
	int2lcd(bps[sub_ind1+1]._Ti,'#',0); 
   	if(sub_ind1<NUMIST-2) int2lcd(bps[sub_ind1+2]._Ti,'#',0);
	else sub_bgnd(" ",'#',0);
	
	int2lcdyx(plazma_25,0,14,0);

	}

else if(ind==iFWabout)
	{
	bgnd_par(	" Версия             ",
				" Сборка  0000.00.00 ",
				"                    ",
				"                    ");
	int2lcdyx(BUILD_YEAR,1,12,0);
	int2lcdyx(BUILD_MONTH,1,15,0);
	int2lcdyx(BUILD_DAY,1,18,0);
	
	sprintf(&lcd_buffer[9],"%d.%d.%d",HARDVARE_VERSION,SOFT_VERSION,BUILD);
	}
	
else if((ind==iSet_prl)||(ind==iK_prl)||(ind==iSpc_prl_vz)
	||(ind==iSpc_prl_ke)||(ind==iAusw_prl)||(ind==iPrltst)||(ind==iPrlVZ1)||(ind==iPrlVZ2)
	||(ind==iPrl_Def_220_IPS_TERMOKOMPENSAT)||(ind==iSet_prl_FSO_inf))
	{
	bgnd_par("  Введите  пароль   ",sm_,sm_,sm_);
	int2lcdyx(parol[0],1,8,0);
     int2lcdyx(parol[1],1,9,0);
     int2lcdyx(parol[2],1,10,0);
     lcd_buffer[48+sub_ind]='¤';
	}

else if(ind==iSet_220_IPS_TERMOKOMPENSAT)
	{
	ptrs[0]=		" Стандартные        ";
	ptrs[1]=		" Время и дата       ";
	ptrs[2]=		" Синхронизация      ";
	ptrs[3]=		"   времени и даты   ";
	ptrs[4]=		" Структура          ";
	ptrs[5]=		" Батарея            ";
	ptrs[6]=		" Выход              ";
	ptrs[7]=		" Зв.сигн.   (       ";
	ptrs[8]=		" Отключение сигнала ";
	ptrs[9]=		"  аварии    )       ";
	ptrs[10]=		" АПВ источников     ";
	ptrs[11]=		" Паралл.работа z    ";
	ptrs[12]=		" Umaх.аварбпс=    !В";
	ptrs[13]=		" Umin.аварбпс=    ZВ";
	ptrs[14]=		" Umin.сети=  &В     ";
	ptrs[15]=		" Umax.сети=  FВ     ";
	ptrs[16]=		" Imaх =      ]A     ";
	ptrs[17]=		" Imin =      {A     ";
	ptrs[18]=		" Tз.вкл.а.с. yс     ";
	ptrs[19]=		" tи.maх=     $°C    ";
	ptrs[20]=		" tи.сигн=    v°C    ";
	ptrs[21]=		" Внешние датчики    ";
	ptrs[22]=      	" Контроль выходного ";
	ptrs[23]=      	" напряжения         ";
	ptrs[24]=      	" Термокомпенс.     q";
	ptrs[25]=      	" Время ротации      ";
	ptrs[26]=      	" источников    lчас.";
	ptrs[27]=      	" Автономная работа  ";
	ptrs[28]=      	" источников         ";
	ptrs[29]=      	" Дополнительное реле";
	ptrs[30]=      	" Блокировка ИПС     ";
	ptrs[31]=      	" Серийный N        w";
	ptrs[32]=		" MODBUS ADRESS     <";
	ptrs[33]=		" MODBUS BAUDRATE    ";
	ptrs[34]=		"                  >0";
	ptrs[35]=		" MODBUS PARITY     f";
	ptrs[36]=		" Ethernet           ";
	ptrs[37]=		" Порог ресурса      ";
	ptrs[38]=		" вентилятора      ^ч";
	ptrs[39]=		" Выравнивание токов ";
	ptrs[40]=		" Стартовый шим    (%";
	ptrs[41]=		" Проверка цепи      ";
	ptrs[42]=		" батареи - )        ";
	ptrs[43]=		" Скорость регулир.  ";
	ptrs[44]=		"    &               ";
	ptrs[45]=		" Блок допреле       ";
	ptrs[46]=		" РКИ                "; 
	ptrs[47]=		" Сетевые вводы      ";	//o_13
	//o_12_s
	ptrs[48]=		" LVBD               ";
	ptrs[49]=		" Модуль сбора ДС    ";
	ptrs[50]=		" Спецзаряды с откл.-";
	ptrs[51]=		" нием нагрузки W    ";	
	ptrs[52]=		" Работа от АКБ/Сети ";	 
	ptrs[53]=		" Выход              ";
	ptrs[54]=		" Калибровки         "; 
	ptrs[55]=		"                    ";        
    //o_12_s    
	
	if((sub_ind-index_set)>2)index_set=sub_ind-2;
	else if(sub_ind<index_set)index_set=sub_ind;
	bgnd_par("     УСТАНОВКИ      ",
			ptrs[index_set],ptrs[index_set+1],ptrs[index_set+2]);

	pointer_set(1);	
	
	if(index_set<22)
		{	
		if(ZV_ON)sub_bgnd("ВКЛ.",'(',0);
		else sub_bgnd("ВЫК.",'(',0);
		if(AV_OFF_AVT)sub_bgnd("автом.",')',0);
		else sub_bgnd("ручн.",')',0);
		if(PAR)sub_bgnd("ВКЛ.",'z',0);
		else sub_bgnd("ВЫК.",'z',0);
		int2lcd(UMAX,'!',1);
		int2lcd((UB20-DU),'Z',1);
		int2lcd(UB0,'@',1);
		int2lcd(UB20,'#',1);
		int2lcd(UMN,'&',0);
		}
	int2lcd(UMAXN,'F',0);  
	int2lcd(TMAX,'$',0);
	int2lcd(IMAX,']',1);
	int2lcd(IMIN,'{',1);
	int2lcd(TZAS,'y',0);
	int2lcd(TSIGN,'v',0); 
	int2lcd(POWER_CNT_ADRESS,'+',0);
	if(UBM_AV)
		{
		int2lcd(UBM_AV,'Q',0);
		} 
	else sub_bgnd("ВЫКЛ.",'Q',-2);


	long2lcd_mmm(AUSW_MAIN_NUMBER,'w',0);
	if(index_set>19)
		{
		if(TERMOKOMPENS)sub_bgnd("ВКЛ.",'q',-3);
		else sub_bgnd("ВЫКЛ.",'q',-4);
		}
	int2lcd(MODBUS_ADRESS,'<',0);
	int2lcd(MODBUS_BAUDRATE,'>',0);

	if((FORVARDBPSCHHOUR<=0)||(FORVARDBPSCHHOUR>500)) {
		sub_bgnd("ВЫКЛ.",'l',0);
	} else {
		int2lcd(FORVARDBPSCHHOUR,'l',0);	
	}
/*	if(MODBUS_PARITY==0) 		sub_bgnd("ВЫКЛ.",'f',-4);
	else if(MODBUS_PARITY==1) 	sub_bgnd("ODD",'f',-2);
	else 						sub_bgnd("EVEN",'f',-3); */

	//int2lcdyx(sub_ind,0,3,0);lc640_write_int(EE_MODBUS_BAUDRATE,MODBUS_BAUDRATE);
	//int2lcdyx(index_set,0,1,0);
	int2lcd(PWM_START,'(',0);
	if(TVENTMAX==0)sub_bgnd("выкл.",'^',-3);
	else int2lcd(TVENTMAX*10,'^',0);
	if(KB_ALGORITM==1)	sub_bgnd("1-о ступ.",')',0);
	else if(KB_ALGORITM==2)	sub_bgnd("2-х ступ.",')',0);
	else 				sub_bgnd("3-х ступ.",')',0);
	if(REG_SPEED==2)	sub_bgnd("стандарт/2",'&',0);
	else if(REG_SPEED==3)	sub_bgnd("стандарт/3",'&',0);
	else if(REG_SPEED==4)	sub_bgnd("стандарт/4",'&',0);
	else if(REG_SPEED==5)	sub_bgnd("стандарт/5",'&',0);
	else 				sub_bgnd("стандарт",'&',0);
	if(SMART_SPC)	  	sub_bgnd("вкл.",'W',0);
	else 				sub_bgnd("выкл.",'W',0);

	int2lcdyx(lc640_read_int(EE_MODBUS_BAUDRATE),0,3,0);

	}

else if (ind==iDef_220_IPS_TERMOKOMPENSAT)
	{ 
	ptrs[0]		=" ИПС380/220-45АТКИ17";
	ptrs[1]		=" ИПС380/220-45-17-NN";
	ptrs[2]		=" ИПС220/220-10АТКИ17";
	ptrs[3]		=" ИПС380/110-90АТКИ9 ";
	ptrs[4]		=" ИПС380/220-ТКИ18   ";
	ptrs[5]		=" ИПС220/220-25АТКИ17";
	ptrs[6]		=" ИПС220/220-25АТКИ18";
	ptrs[7]		=" ИПС220/220-25АТКИ20";
//	ptrs[5]=" УКУ 207.131        ";

	ptrs[8]		=sm_exit;
	ptrs[9]		="                    ";
	ptrs[10]	="                    ";
	if(bFL5)ptrs[default_temp]=sm_;
	
	if(sub_ind<index_set) index_set=sub_ind;
	else if((sub_ind-index_set)>2) index_set=sub_ind-2;

    	bgnd_par("СТАНДАРТНЫЕ УСТ.-КИ ",ptrs[index_set],ptrs[index_set+1],ptrs[index_set+2]);
	
	pointer_set(1);
	} 	

else if(ind==iSet_T)
	{
	static char phase_cnt;
	if(++phase_cnt>=15)
	     {
	     phase_cnt=0;
	     if(++phase>=3)phase=0;
	     }
	ptrs[0]=sm_time;
	ptrs[1]=sm_;
	if(phase==0)ptrs[2]="     <> - выбор     ";
     if(phase==1)ptrs[2]="   ^v - установка   ";
     if(phase==2)ptrs[2]="     ¤  - выход     ";
	
	bgnd_par(" УСТАНОВКА  ВРЕМЕНИ ",ptrs[0],ptrs[1],ptrs[2]);
     if(sub_ind==0)lcd_buffer[42]='^';
     else if(sub_ind==1)lcd_buffer[45]='^';
     else if(sub_ind==2)lcd_buffer[48]='^';
     else if(sub_ind==3)lcd_buffer[51]='^';
     else if(sub_ind==4)lcd_buffer[54]='^';
     else if(sub_ind==5)lcd_buffer[58]='^';
  
 	int2lcd(RTC_SEC,'&',0);
 	int2lcd(RTC_MIN,'^',0);
 	int2lcd(RTC_HOUR,'%',0);
 	
 	int2lcd(RTC_DAY,'<',0);
 	sub_bgnd(sm_mont[RTC_MONTH],'>',0);
 	int2lcd(RTC_YEAR,'{',0);
 	if(bFL2)
 	     {
 	     lcd_buffer[find(':')]=' ';
 	     lcd_buffer[find(':')]=' ';
 	     } 

	//int2lcdyx(rtc_counter_get(),3,19,0);		
	} 

else if(ind==iStr_220_IPS_TERMOKOMPENSAT)
	{
	ptrs[0]=" Батарей           @";
	ptrs[1]=" Источников        !";
	ptrs[2]=" Датчиков темпер.  #";
	ptrs[3]=" Мониторов АКБ     %";
	ptrs[4]=" Сухих контактов   $";
	ptrs[5]=" РКИ               &";
	ptrs[6]=" Сетевых вводов    *";
	ptrs[7]=" Блоков доп.реле   ^";
	ptrs[8]=" Модуль сбора ДС   ]";
	ptrs[9]=" Модуль LVBD       ?";	 //o_12
	ptrs[10]=" Выход              "; //o_12		
	
	if(sub_ind<index_set) index_set=sub_ind;
	else if((sub_ind-index_set)>2) index_set=sub_ind-2;
	bgnd_par(	"      СТРУКТУРА     ",
				ptrs[index_set],
				ptrs[index_set+1],
				ptrs[index_set+2]);
	
	pointer_set(1);

	int2lcd(NUMBAT,'@',0);
	int2lcd(NUMIST,'!',0); 
	int2lcd(NUMDT,'#',0);
	int2lcd(NUMMAKB,'%',0);
	int2lcd(NUMSK,'$',0);
	int2lcd(num_rki,'&',0);
	int2lcd(num_net_in,'*',0);
	int2lcd(NUMBDR,'^',0);
	int2lcd(NUMENMV,']',0);	
	int2lcd(NUMLVBD,'?',0);	//o_12
	} 
	
if(show_mess_cnt)
	{
	show_mess_cnt--;
	bgnd_par(show_mess_p1,show_mess_p2,show_mess_p3,show_mess_p4);
	int2lcd(show_mess_number_,'@',show_mess_komma);
	}	
}


#define BUT0	16
#define BUT1	17
#define BUT2	18
#define BUT3	19
#define BUT4	20   
#define BUT_MASK (1UL<<BUT0)|(1UL<<BUT1)|(1UL<<BUT2)|(1UL<<BUT3)|(1UL<<BUT4)

#define BUT_ON 4
#define BUT_ONL 20 

#define butLUR_  101
#define butU   253
#define butUE   252
#define butU_  125
#define butD   251
#define butDE   250
#define butD_  123
#define butL   247
#define butL_  119
#define butR   239
#define butR_  111
#define butE   254
#define butE_  126
#define butEL_  118
#define butUD  249
#define butUD_  121
#define butLR   231
#define butLR_   103
#define butED_  122
#define butDR  135
#define butDL  143
#define butDR_  107
#define butDL_  115

#define BUT_ON 4
#define BUT_ONL 20 
//-----------------------------------------------
void but_drv(void)
{
char i;
//LPC_GPIO1->FIODIR|=(1<<21);
//LPC_GPIO1->FIOPIN&=~(1<<21);
//LPC_GPIO1->FIODIR&=~((1<<22)|(1<<23)|(1<<24)|(1<<25)|(1<<26));
//LPC_PINCON->PINMODE3&=~((1<<12)|(1<<13)|(1<<14)|(1<<15)|(1<<16)|(1<<17)|(1<<18)|(1<<19)|(1<<20)|(1<<21));

//LPC_GPIO2->FIODIR|=(1<<8);
//LPC_GPIO2->FIOPIN&=~(1<<8);

gpio_init(LCD_DATA_GPIO, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, LCD_D0_PIN);
gpio_init(LCD_DATA_GPIO, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, LCD_D1_PIN);
gpio_init(LCD_DATA_GPIO, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, LCD_D2_PIN);
gpio_init(LCD_DATA_GPIO, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, LCD_D3_PIN);
gpio_init(LCD_DATA_GPIO, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, LCD_D4_PIN);

for(i=0;i<200;i++)
{
__nop();
__nop();
__nop();
__nop();
__nop();
__nop();
__nop();
__nop();
}



but_n=(((gpio_input_port_get(LCD_DATA_GPIO))&(0x001F<<LCD_DATA_GPIO_SCHIFT))>>LCD_DATA_GPIO_SCHIFT)|0xe0;



if((but_n==0xff)||(but_n!=but_s))
 	{
	speed=0;
 
   	if (((but0_cnt>=BUT_ON)||(but1_cnt!=0))&&(!l_but))
  		{
   	     n_but=1;
          but=but_s;

          }
   	if (but1_cnt>=but_onL_temp)
  		{
   	     n_but=1;
 
          but=but_s&0x7f;
          }
    	l_but=0;
   	but_onL_temp=BUT_ONL;
    	but0_cnt=0;
  	but1_cnt=0;          
     goto but_drv_out;
  	}
else if(but_n==but_s)
 	{
  	but0_cnt++;
  	if(but0_cnt>=BUT_ON)
  		{
   		but0_cnt=0;
   		but1_cnt++;
   		if(but1_cnt>=but_onL_temp)
   			{              
    			but=but_s&0x7f;
    			but1_cnt=0;
    			n_but=1;
    			     
    			l_but=1;
			if(speed)
				{
    				but_onL_temp=but_onL_temp>>1;
        			if(but_onL_temp<=2) but_onL_temp=2;
				}    
   			}
  		}
 	}
but_drv_out: 
but_s=but_n; 
 
plazma_SS++; 
}

//-----------------------------------------------
void but_an(void)
{
//signed short temp_SS;
/*signed short deep,i,cap,ptr;*/
//char av_head[4];
if(!n_but)return;
n_but=0;

if(but==butUD)
     {
     if(ind!=iDeb)
		{
		c_ind=a_ind;
		tree_up(iDeb,0,0,0);
		}
	else 
		{
		tree_down(0,0);
		}
	}

else if(ind==iDeb)
	{
	if(but==butR)
		{
		sub_ind++;
		index_set=0;
		gran_ring_char(&sub_ind,0,31);
		}
	else if(but==butL)
		{
		sub_ind--;
		index_set=0;
		gran_ring_char(&sub_ind,0,31);
		}
		
	else if(sub_ind==1)
		{
		if(but==butU)
	     	{
	     	sub_ind1--;
	     	gran_char(&sub_ind1,0,30);
	     	}
		if(but==butD)
	     	{
	     	sub_ind1++;
	     	gran_char(&sub_ind1,0,30);
	     	}
		if(but==butUE)
	     	{
//	     	cntrl_stat_pwm++;
//	     	gran(&cntrl_stat_pwm,0,1000);
	     	}
		if(but==butDE)
	     	{
//	     	cntrl_stat_pwm--;
//	     	gran(&cntrl_stat_pwm,0,1000);
	     	}	     
		if(but==butE)
	     	{
	     	/*SET_REG(C2GSR,3,24,8);
			C2MOD=0;
			 bOUT_FREE2=1;*/

			 // CAN interface 1, use IRQVec7, at 125kbit
//can2_init(7,8,CANBitrate250k_60MHz);

// Receive message with ID 102h on CAN 1
//FullCAN_SetFilter(2,0x18e);
			 }

		if(but==butE)
	     	{
			//lc640_write_int(EE_BAT1_ZAR_CNT,10);
			//ind_pointer=0;
			ind=(i_enum)0;
			sub_ind=0;
			sub_ind1=0;
			sub_ind2=0;
			index_set=0;
			}
	     
			
		}
	else if(sub_ind==3)
		{
		if(but==butU)
	     	{
	     	sub_ind1--;
	     	modbus_transmit_frame(modbus_plazma_buff,5);
	     	}
		if(but==butD)
	     	{
	     	sub_ind1++;
	     	gran_char(&sub_ind1,0,1);
	     	}
		}

	else if(sub_ind==4)
		{
		if(but==butU)
	     	{
	     	sub_ind1--;
	     	//modbus_transmit_big_frame(5,4,&reg_func4[0],10);
	     	}
		if(but==butD)
	     	{
	     	sub_ind1++;
	     	gran_char(&sub_ind1,0,1);
	     	}
		}				
	 else if(sub_ind==5)
	 	{
		if(but==butE_)
		{
		//can1_init(BITRATE62_5K6_25MHZ);
		//FullCAN_SetFilter(0,0x18e);
		//LPC_CAN1->MOD&=~(1<<0);
		}
		}
	else if(sub_ind==7)
		{
		if(but==butU)
	     	{
	     	sub_ind1--;
			gran_char(&sub_ind1,0,3);
	     	}
		if(but==butD)
	     	{
	     	sub_ind1++;
	     	gran_char(&sub_ind1,0,3);
	     	}
		if(but==butE)
			{
			if(sub_ind1==0)lc640_write(3,lc640_read(3)+1);
			else if(sub_ind1==1)lc640_write(4,lc640_read(4)+1);
			else if(sub_ind1==2)lc640_write(5,lc640_read(5)+1);
			else if(sub_ind1==3)lc640_write(6,lc640_read(6)+1);
			}
		if(but==butL)
			{
			if(sub_ind1==0)lc640_write(3,lc640_read(3)-1);
			else if(sub_ind1==1)lc640_write(4,lc640_read(4)-1);
			else if(sub_ind1==2)lc640_write(5,lc640_read(5)-1);
			else if(sub_ind1==3)lc640_write(6,lc640_read(6)-1);
			}			
		}
	 else if(sub_ind==14)
	 	{
		if(but==butE)
			{
			//sntp_requ ();
			}
		}

	else if(sub_ind==1)
		{
		if(but==butU)
	     	{
	     	sub_ind1--;
	     	gran_char(&sub_ind1,0,1);
	     	}
		if(but==butD)
	     	{
	     	sub_ind1++;
	     	gran_char(&sub_ind1,0,1);
	     	}
		}		
		
		
			
     else if(but==butU)
	     {
	     index_set--;
	     gran_char(&index_set,0,4);
	     //lc640_write_int(ptr_ki_src[0],lc640_read_int(ptr_ki_src[0])+10);
	     }	
     else if(but==butD)
	     {
	     index_set++;
	     gran_char(&index_set,0,4); 
	     //lc640_write_int(ptr_ki_src[0],lc640_read_int(ptr_ki_src[0])-10);
	     }	
     else if(but==butE)
         	{
          //a=b[--ptr_ind];
          //can1_out(1,2,3,4,5,6,7,8);
          }   
          
     else if(but==butE_)
         	{
          //a=b[--ptr_ind];
          //can1_out_adr(TXBUFF,3);
          }                      				
	}

else if(ind==iMn_220_IPS_TERMOKOMPENSAT)
	{
	if((NUMBAT>5)||(NUMBAT<0))NUMBAT=0;
	if((NUMIST>50)||(NUMIST<0))NUMIST=0;
	if((SMART_SPC!=0)&&(SMART_SPC!=1))SMART_SPC=0;
	if((num_rki>1)/*||(num_rki<0)*/) num_rki=0;
	if((num_net_in>3)/*||(num_rki<0)*/) num_net_in=0;
	if((NUMLVBD>1)||(NUMLVBD<0))NUMLVBD=0;//o_12
	if(but==butD)
		{
		sub_ind++;
		if((sub_ind==(5+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)/*+NUMBAT*/))	 && (SMART_SPC))
			{
			index_set=sub_ind+2;
			}
		else if((sub_ind==(6+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)/*+NUMBAT*/)) && (SMART_SPC))
			{
			sub_ind+=2;
			index_set=sub_ind+2;
			}
		else if((sub_ind==(9+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)/*+NUMBAT*/)) && SMART_SPC)
			{
			sub_ind+=2;
			//index_set=sub_ind+2;
			}
		else if((sub_ind==(10+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)/*+NUMBAT*/))  && SMART_SPC)
			{
			//index_set=sub_ind+2;
			}

		else if((sub_ind==(9+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0))) && SMART_SPC) sub_ind+=2;
		else if((sub_ind==(10+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0))) && SMART_SPC) sub_ind++;

		gran_char(&sub_ind,0,12+NUMIST+(NUMEXT!=0)+(num_rki!=0)+(num_net_in!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD); //o_12
		}
	else if(but==butU)
		{
		sub_ind--;
		/*if((sub_ind==(7+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)+NUMBAT)) && SMART_SPC)
			{
			sub_ind--;
			index_set=sub_ind+2;
			}
		else*/ if((sub_ind==(7+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)/*+NUMBAT*/)) && SMART_SPC)
			{
			sub_ind-=2;
			index_set=sub_ind+2;
			}
/*		else if((sub_ind==(10+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)+NUMBAT)) && SMART_SPC)
			{
			sub_ind--;
			index_set=sub_ind+2;
			} */
		else if((sub_ind==(10+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)/*+NUMBAT*/)) && SMART_SPC)
			{
			sub_ind-=2;
			index_set=sub_ind+2;
			}
		gran_char(&sub_ind,0,12+NUMIST+(NUMEXT!=0)+(num_rki!=0)+(num_net_in!=0)+((SMART_SPC)*6)+NUMBAT+NUMLVBD); //o_12
		}		
 	else if(but==butR)
		{
		//ind=iMn;
		//sub_ind=0;
		//speedz_mem_hndl(1);
		}
	else if(but==butR_)
		{
		//ind=iMn;
		//sub_ind=0;
		//speedz_mem_hndl(5);
		tree_up(iSet_220_IPS_TERMOKOMPENSAT,0,0,0);
		}
	else if(but==butL)
		{
		//ind=iMn;
		sub_ind=0;
		//speedz_mem_hndl(0);
		}
	else if(but==butL_)
		{
		//ind=iMn;
		sub_ind=0;
		//speedz_mem_hndl(10);
		}
	else if(but==butD_)
		{
		sub_ind=(9+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0)));
		}

	else if(but==butLR_)
		{
/*			tree_up(iSet_prl,0,0,0);
		     ret(50);
		     parol_init(); */

		load_U=1234;
		avar_uout_hndl(1);
		}
				
	else if(but==butE)
		{
		if(sub_ind==0)
			{ 
			if(avar_ind_stat)
				{	
				uku_or_rki=0;  //oleg_start
				//ind=iAv_view;
				//sub_ind=0;
				tree_up(iAv_view,0,0,0);
				while(!(avar_ind_stat&(1<<sub_ind)))
					{
					sub_ind++;
					if(sub_ind>=32)
						{
						if(!rki_avar1_ind_stat) tree_down(0,0);	//oleg_start добавил if(!rki_avar1_ind_stat)
						avar_ind_stat=0;
						}
					}
				}
			else if(ips_bat_av_stat[0])
				{
				ips_bat_av_stat[0]=0;	
				uku_or_rki=0; 
				tree_up(iAv_view,0,0,0); 
				sub_ind=29;
				}
			else if(ips_bat_av_stat[1])
				{
				ips_bat_av_stat[1]=0;	
				uku_or_rki=0; 
				tree_up(iAv_view,0,0,0); 
				sub_ind=29;
				}
			//oleg_start
			else if(rki_avar1_ind_stat)
				{
				uku_or_rki=1;
				tree_up(iAv_view,0,0,0);
				while(!(rki_avar1_ind_stat&(1<<(sub_ind) )))
					{
					sub_ind++;
					if(sub_ind>=32)
						{
						if(!avar_ind_stat) tree_down(0,0);
						rki_avar1_ind_stat=0;
						}
					}
				}
				//oleg_end																								
			}
		else if((sub_ind>=2)&&(sub_ind<(2+NUMBAT))&&(NUMBAT))
		    	{
		    	tree_up(iBat_ZVU,0,0,sub_ind-2);
		    	} 
		else if((sub_ind>1+NUMBAT)&&(sub_ind<=(NUMIST+NUMBAT+1)))
		    	{
		    	tree_up(iBps_elteh,0,0,sub_ind-2-NUMBAT);
		    	}
		else if(sub_ind==(2+NUMIST+NUMBAT/*+NUMINV*/))
			{
			if((AUSW_MAIN==22035)||(AUSW_MAIN==22033)||(AUSW_MAIN==22063)||(AUSW_MAIN==22023)||(AUSW_MAIN==22043)||(AUSW_MAIN==22018))
				{
				tree_up(iNet3,0,0,0);
		     	ret(1000);
				}
			else if(AUSW_MAIN==22044)
				{
				tree_up(iNet3LIN,0,0,0);
		     	ret(1000);
				}
			else
				{
				tree_up(iNet,0,0,0);	
				ret(1000);		
				}
			}
/*		else if(sub_ind==(2+NUMBAT+NUMIST))
			{
			tree_up(iLoad,0,0,0);
		     ret(1000);
			} */
			// oleg_start
		else if((sub_ind==(3+NUMBAT+NUMIST))&&(num_net_in))	// вход в подменю сетевые вводы
			{
			if(but==butE)
		     	{
		     	tree_up(iNET_IN,0,0,0);
				ret(1000);
				}
			}
		else if((sub_ind==(3+NUMBAT+NUMIST+(num_net_in!=0)))&&(num_rki))  // вход в подменю РКИ
			{
			if(but==butE)
		     	{
		     	tree_up(iRKI,0,0,0);
				ret(1000);
				}
			}
			// oleg_end
		else if((sub_ind==(3+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)))&&(NUMEXT))
			{
			tree_up(iExtern_220_ZVU,0,0,0);
		     ret(1000);
			}
		//o_12_s
	   	else if((sub_ind==(3+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)))&&(NUMLVBD))
			{
			tree_up(iLVBD,0,0,0);
		     ret(1000);
			}

		//o_12_e
		else if(sub_ind==(3+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)+NUMLVBD)) //o_12
			{
			speedChargeStartStop();
			}

		else if(sub_ind==(4+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)+NUMLVBD)) //o_12
			{
			//tree_up(iSpc_termocompensat,0,0,0);
		     //ret(1000);
		/*	if(VZ_KIND==0)
				{ */
				if(spc_stat==spcOFF)vz_start(VZ_HR);
				else if(spc_stat==spcVZ)vz_stop();
				if(hv_vz_stat!=hvsOFF)
					{
					hv_vz_stat=hvsOFF;
					lc640_write(EE_HV_VZ_STAT,hvsOFF);
					}
		/*		}
			else 
				{
				averageChargeStartStop();
				if(spc_stat==spcVZ)vz_stop();
				} */
			}
		else if((sub_ind==(5+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)+NUMLVBD)) && (SMART_SPC)) //o_12
			{
			if(but==butE)
				{
				if(vz1_stat==vz1sOFF)
					{
			     	tree_up(iPrlVZ1,0,0,0);
		     		parol_init();
		     		}
				else 
					{
					vz1_stop();
					uz_mem_hndl(10);
					}
				}
			}

		else if(sub_ind==(2+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			if(but==butE)
				{
				if(vz2_stat==vz2sOFF)
					{
			     	tree_up(iPrlVZ2,0,0,0);
		     		parol_init();
		     		}
				else 
					{
					vz2_stop();
					fz_mem_hndl(10);
					}
				}
			}

		else if(sub_ind==(5+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0)+ (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			tree_up(iSet_prl,0,0,0);
		     ret(50);
		     parol_init();
			}
		else if(sub_ind==(6+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			if(but==butE_)avar_uout_hndl(1);
			tree_up(iLog,0,0,0);
		     ret(1000);
			}
		else if(sub_ind==(7+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD))  //o_12
			{
			sub_ind=0;
			}
	/*	else if(sub_ind==(8+NUMBAT+NUMIST+NUMINV+(NUMEXT!=0)))
			{
			tree_up(iBatLog,0,0,0);
		     ret(1000);
			} */
/*		else if(sub_ind==(9+NUMBAT+NUMIST+NUMINV+(NUMEXT!=0)))
			{
			tree_up(iBatLog,0,0,1);
		     ret(1000);
			}*/
		else if(sub_ind==(8+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			if(but==butE)
		     	{
		     	tree_up(iPrltst,0,0,0);
		     	parol_init();
		     	}
			}
		else if(sub_ind==(9+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			if(but==butE)
		     	{
		     	tree_up(iBps_list,0,0,0);
		     	}
			}
		else if(sub_ind==(10+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			if(but==butE)
		     	{
		     	tree_up(iFWabout,0,0,0);
		     	}
			}
		else if(sub_ind==(11+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			if(but==butE)
		     	{
		     	tree_up(iSpecInf,0,0,0);
		     	}
			}
		else if(sub_ind==(12+NUMBAT+NUMIST+(num_rki!=0)+(num_net_in!=0)+(NUMEXT!=0) + (6*(SMART_SPC!=0))+NUMLVBD)) //o_12
			{
			if(but==butE)
		     	/*{
		     	ke_start(0);
		     	}*/
				{
            	tree_up(iSpc_prl_ke,0,0,0);
            	parol_init();
				}
			}
		}
    }

else if(ind==iNET_IN){ // подменю сетевые вводы
	ret(1000);
	if(but==butD){
		sub_ind++;
		if(sub_ind==11) sub_ind=13;
		gran_char(&sub_ind,0,23);
	}
	else if(but==butU)
		{
		sub_ind--;
		if(sub_ind==12) sub_ind=10;
		gran_char(&sub_ind,0,23);
		}
	else if(but==butL || but==butE)
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	else if(but==butD_)
		{
		sub_ind=23;
		}
	else if(but==butU_)	sub_ind=0;	


}

else if(ind==iNet)
	{
	ret(1000);
	if((but==butL)||(but==butE))
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	}

else if((ind==iNet3)||(ind==iNet3LIN))
	{
	ret(1000);
	ret_ind(0,0,0);
	if (but==butU)
		{      
		sub_ind--;
		gran_char(&sub_ind,0,4);
		}
		
	else if (but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,4);
		}
	else if((but==butL)||((but==butE)&&(sub_ind==4)))
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	}
else if(ind==iNetEM)
	{
	ret(1000);
	ret_ind(0,0,0);
	if (but==butU)
		{      
		sub_ind--;
		gran_char(&sub_ind,0,4);
		}
		
	else if (but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,4);
		}
	else if((but==butL)||((but==butE)&&(sub_ind==4)))
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	}
	
else if(ind==iBps_elteh)
	{
	ret_ind(0,0,0);
	if (but==butU)
		{      
		sub_ind--;
		if(sub_ind==3)sub_ind=1;
		else if(sub_ind==1)sub_ind=0;
		gran_char(&sub_ind,0,simax);
		}
		
	else if (but==butD)
		{
		sub_ind++;
		if(sub_ind<3)sub_ind=3;
		if(sub_ind==4)index_set=3;
		if(sub_ind==5)sub_ind=6;
		gran_char(&sub_ind,0,simax);
		}

	else if((but==butE_)&&(sub_ind==6))
		{
		intern_bus_can_transmit(sub_ind1,sub_ind1,CMND,VENT_RES,0,0,0,0);
		}		
	else if((but==butE)&&(sub_ind==7))
		{
		intern_bus_can_transmit(sub_ind1,sub_ind1,CMND,ALRM_RES,0,0,0,0);
		}
				
	else if(((but==butE)&&(sub_ind==8))||(but))
		{
	     tree_down(0,0);
	     ret(0);
		}	
		
	}			

else if(ind==iTst_220_IPS_TERMOKOMPENSAT)
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,10+NUMIST + 8*(NUMBDR==1));
		phase=0;
		tst_state[0]=tstOFF;
		tst_state[1]=tstOFF;
		tst_state[2]=tstOFF;
		tst_state[3]=tstOFF;
		tst_state[4]=tstOFF;
		tst_state[5]=tstOFF;
		tst_state[6]=tstOFF;
		tst_state[7]=tstOFF;
		tst_state[8]=tstOFF;

		if(sub_ind==1)
			{
			sub_ind=2;
			index_set=1;
			}
		if(sub_ind==3)
			{
			sub_ind=4;
			index_set=3;
			}
		if(sub_ind==5)
			{
			sub_ind=6;
			index_set=5;
			}
		if(sub_ind==7)
			{
			sub_ind=8;
			index_set=7;
			}

		if(sub_ind==(8+NUMIST))
			{
			index_set=(7+NUMIST);
			}

		if((sub_ind==(9+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(10+NUMIST);
			index_set=(9+NUMIST);
			}
		if((sub_ind==(11+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(12+NUMIST);
			index_set=(11+NUMIST);
			}
		if((sub_ind==(13+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(14+NUMIST);
			index_set=(13+NUMIST);
			}
		if((sub_ind==(15+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(16+NUMIST);
			index_set=(15+NUMIST);
			}
		}

	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,10+NUMIST + 8*(NUMBDR==1));
		phase=0;
		tst_state[0]=tstOFF;
		tst_state[1]=tstOFF;
		tst_state[2]=tstOFF;
		tst_state[3]=tstOFF;
		tst_state[4]=tstOFF;
		tst_state[5]=tstOFF;
		tst_state[6]=tstOFF;
		tst_state[7]=tstOFF;
		tst_state[8]=tstOFF;

		if((sub_ind==(15+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(14+NUMIST);
			index_set=(13+NUMIST);
			}
		if((sub_ind==(13+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(12+NUMIST);
			index_set=(11+NUMIST);
			}
		if((sub_ind==(11+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(10+NUMIST);
			index_set=(9+NUMIST);
			}
		if((sub_ind==(9+NUMIST))&&(NUMBDR==1))
			{
			sub_ind=(8+NUMIST);
			index_set=(7+NUMIST);
			}


		
		if(sub_ind==7)
			{
			sub_ind=6;
			index_set=4;
			} 
		if(sub_ind==5)
			{
			sub_ind=4;
			index_set=5;
			} 
		if(sub_ind==3)
			{
			sub_ind=2;
			//index_set=5;
			}
		if(sub_ind==1)
			{
			sub_ind=0;
			//index_set=5;
			}
		}

	else if(sub_ind==0)
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[0]==tstOFF) tst_state[0]=tst1;
			else if(tst_state[0]==tst1) tst_state[0]=tst2;
			else tst_state[0]=tstOFF; 
			}
		else if(but==butL)
			{
			if(tst_state[0]==tst2) tst_state[0]=tst1;
			else if(tst_state[0]==tstOFF) tst_state[0]=tst2;
			else tst_state[0]=tstOFF; 
			}
		}
		
		
	else if(sub_ind==2)
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[2]==tstOFF) tst_state[2]=tst1;
			else if(tst_state[2]==tst1) tst_state[2]=tst2;
			else tst_state[2]=tstOFF;
			}
		else if(but==butL)
			{
			if(tst_state[2]==tst2) tst_state[2]=tst1;
			else if(tst_state[2]==tstOFF) tst_state[2]=tst2;
			else tst_state[2]=tstOFF;
			}
		}

	else if(sub_ind==4)
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[1]==tstOFF) tst_state[1]=tst1;
			else if(tst_state[1]==tst1) tst_state[1]=tst2;
			else tst_state[1]=tstOFF;
			}
		else if(but==butL)
			{
			if(tst_state[1]==tst2) tst_state[1]=tst1;
			else if(tst_state[1]==tstOFF) tst_state[1]=tst2;
			else tst_state[1]=tstOFF;
			}
		}
	else if(sub_ind==6)
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[3]==tstOFF) tst_state[3]=tst1;
			else if(tst_state[3]==tst1) tst_state[3]=tst2;
			else tst_state[3]=tstOFF;
			}
		else if(but==butL)
			{
			if(tst_state[3]==tst2) tst_state[3]=tst1;
			else if(tst_state[3]==tstOFF) tst_state[3]=tst2;
			else tst_state[3]=tstOFF;
			}
		}
	else if((sub_ind>=8)&&(sub_ind<(8+NUMIST))&&(NUMIST)&&((but==butE)))	
		{
		tree_up(iTst_bps,0,0,sub_ind-8);
		intern_bus_can_transmit(sub_ind1,sub_ind1,CMND,ALRM_RES,0,0,0,0);
		tst_state[5]=tst1;
		tst_state[6]=tstOFF;
		}											

	else if((sub_ind==(8+NUMIST)) &&(NUMBDR==1))
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[5]==tstOFF) tst_state[5]=tst1;
			else if(tst_state[5]==tst1) tst_state[5]=tst2;
			else tst_state[5]=tstOFF;
			}
		else if(but==butL)
			{
			if(tst_state[5]==tst2) tst_state[5]=tst1;
			else if(tst_state[5]==tstOFF) tst_state[5]=tst2;
			else tst_state[5]=tstOFF;
			}
		}

	else if((sub_ind==(10+NUMIST))&&(NUMBDR==1))
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[6]==tstOFF) tst_state[6]=tst1;
			else if(tst_state[6]==tst1) tst_state[6]=tst2;
			else tst_state[6]=tstOFF;
			}
		else if(but==butL)
			{
			if(tst_state[6]==tst2) tst_state[6]=tst1;
			else if(tst_state[6]==tstOFF) tst_state[6]=tst2;
			else tst_state[6]=tstOFF;
			}
		}

	else if((sub_ind==(12+NUMIST))&&(NUMBDR==1))
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[7]==tstOFF) tst_state[7]=tst1;
			else if(tst_state[7]==tst1) tst_state[7]=tst2;
			else tst_state[7]=tstOFF;
			}
		else if(but==butL)
			{
			if(tst_state[7]==tst2) tst_state[7]=tst1;
			else if(tst_state[7]==tstOFF) tst_state[7]=tst2;
			else tst_state[7]=tstOFF;
			}
		}

 	else if((sub_ind==(14+NUMIST))&&(NUMBDR==1))
		{
		if((but==butE)||(but==butR))
			{
			if(tst_state[8]==tstOFF) tst_state[8]=tst1;
			else if(tst_state[8]==tst1) tst_state[8]=tst2;
			else tst_state[8]=tstOFF;
			}
		else if(but==butL)
			{
			if(tst_state[8]==tst2) tst_state[8]=tst1;
			else if(tst_state[8]==tstOFF) tst_state[8]=tst2;
			else tst_state[8]=tstOFF;
			}
		}

	else if(sub_ind==(8+NUMIST+(8*(NUMBDR==1))))
		{
		if(but==butE)
			{
			tree_down(0,0);
			ret(0);
			}
		}
	else if(sub_ind==(9+NUMIST+(8*(NUMBDR==1))))
		{
		if(but==butE)
			{
			bRESET_INT_WDT=1;
			}
		}
	else if(sub_ind==(10+NUMIST+(8*(NUMBDR==1))))
		{
		if(but==butE)
			{
			bRESET_EXT_WDT=1;
			}
		}					
	}
	
else if(ind==iBps_list)
	{
	ret_ind(0,0,0);
	if (but==butU)
		{      
		sub_ind1--;
		gran_char(&sub_ind1,0,NUMIST-2);
		}
		
	else if (but==butD)
		{
		sub_ind1++;
		gran_char(&sub_ind1,0,NUMIST-2);
		}

	else if (but==butD_)
		{
		sub_ind1=NUMIST-2;
		}
				
	else if(but==butR)
		{
		sub_ind=1;
		}
				
	else if(but==butL)
		{
		sub_ind=0;
		}
	else if(but==butE)
		{
		tree_down(0,0);
		}				
	}

else if(ind==iFWabout)
	{
	ret(1000);
	if(but==butE)
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	}
	
else if((ind==iPrl_bat_in_out)||(ind==iSet_prl)||(ind==iK_prl)
	||(ind==iSpc_prl_vz)||(ind==iSpc_prl_ke)||(ind==iAusw_prl)
	||(ind==iPrltst)||(ind==iPrlVZ1)||(ind==iPrlVZ2)||(ind==iLog_reset_prl)
	||(ind==iPrl_Def_220_IPS_TERMOKOMPENSAT)||(ind==iSet_prl_FSO_inf))
	{
	ret(50);
	if(but==butR)
		{
		sub_ind++;
		gran_ring_char(&sub_ind,0,2);
		}
	else if(but==butL)
		{
		sub_ind--;
		gran_ring_char(&sub_ind,0,2);
		}	
	else if(but==butU)
		{
		parol[sub_ind]++;
		gran_ring_char(&parol[sub_ind],0,9);
		}	
	else if(but==butD)
		{
		parol[sub_ind]--;
		gran_ring_char(&parol[sub_ind],0,9);
		}	
	else if(but==butE)
		{
		unsigned short tempU;
		tempU=parol[2]+(parol[1]*10U)+(parol[0]*100U);
		
		if(ind==iPrl_bat_in_out)
		     {
		     if(BAT_IS_ON[sub_ind1]!=bisON)
		          {
		          if(tempU==PAROL_BAT_IN)
		               {
					//tree_up(iPrl_bat_in_sel,0,0,sub_ind1);
					
		               lc640_write_int(ADR_EE_BAT_IS_ON[sub_ind1],bisON);
					lc640_write_int(EE_BAT_TYPE,0);
		               lc640_write_int(ADR_EE_BAT_DAY_OF_ON[sub_ind1],RTC_DAY);
		               lc640_write_int(ADR_EE_BAT_MONTH_OF_ON[sub_ind1],RTC_MONTH);
		               lc640_write_int(ADR_EE_BAT_YEAR_OF_ON[sub_ind1],RTC_YEAR);
		               lc640_write_int(ADR_EE_BAT_C_REAL[sub_ind1],0x5555);
		               lc640_write_int(ADR_EE_BAT_RESURS[sub_ind1],0);
					lc640_write_int(ADR_EE_BAT_ZAR_CNT[sub_ind1],0);
		               
		               lc640_write(KE_PTR,0);
					lc640_write(VZ_PTR,0);
					lc640_write(WRK_PTR,0);
					lc640_write(KE_CNT,0);
					lc640_write(VZ_CNT,0);
					lc640_write(WRK_CNT,0);
					lc640_write(BAT_AVAR_CNT,0);
					lc640_write(BAT_AVAR_PTR,0);					
		               
                         tree_down(0,0);
                         ret(0); 
		               }
		          else
		               {
		               tree_down(0,0);
	    	               show_mess("                    ",
	          				"       Пароль       ",
	          				"     неверный!!!    ",
	          				"                    ",1000);
     	               }
		          }      
               else		          
		          {
		          if(tempU==PAROL_BAT_OUT)
		               {
		               lc640_write_int(ADR_EE_BAT_IS_ON[sub_ind1],bisOFF);
		               lc640_write_int(ADR_EE_BAT_DAY_OF_ON[sub_ind1],RTC_DAY);
		               lc640_write_int(ADR_EE_BAT_MONTH_OF_ON[sub_ind1],RTC_MONTH);
		               lc640_write_int(ADR_EE_BAT_YEAR_OF_ON[sub_ind1],RTC_YEAR);

		               tree_down(0,0);
		               ret(0);
		               
		               }
	               else
		               {
		               tree_down(0,0);
	    	               show_mess("                    ",
	          				"       Пароль       ",
	          				"     неверный!!!    ",
	          				"                    ",1000);
		               }		               
		          }     
               }
		
		else if(ind==iSet_prl)
			{
	     	if(tempU==PAROL_SET) 
				{
				tree_down(0,0);

				#ifdef UKU_220_IPS_TERMOKOMPENSAT
				tree_up(iSet_220_IPS_TERMOKOMPENSAT,0,0,0);
				#endif
				ret(1000);
				}
			else 
				{
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}
			}
		else	if(ind==iK_prl)
			{
	     	if(tempU==PAROL_KALIBR) 
				{
				tree_down(0,0);
				#ifdef UKU
				tree_up(iK,0,0,0);
				#endif
				#ifdef UKU_RSTKM
				tree_up(iK_RSTKM,0,0,0);
				#endif
				#ifdef UKU_3U
				tree_up(iK_3U,0,0,0);
				#endif
				#ifdef UKU_GLONASS
				tree_up(iK_GLONASS,0,0,0);
				#endif
				#ifdef UKU_KONTUR
				tree_up(iK_KONTUR,0,0,0);
				#endif
				#ifdef UKU_6U
				tree_up(iK_6U,0,0,0);
				#endif
				#ifdef UKU_220_V2
				tree_up(iK_220,0,0,0);
				#endif
				#ifdef UKU_220
				if(AUSW_MAIN==22035)
					{
					tree_up(iK_220_380,0,0,0);
		     		
					}
				else
				tree_up(iK_220,0,0,0);
				#endif
				#ifdef UKU_220_IPS_TERMOKOMPENSAT
				if((AUSW_MAIN==22033)||(AUSW_MAIN==22018))
					{
					tree_up(iK_220_IPS_TERMOKOMPENSAT,0,0,0);
		     		
					}
				else if((AUSW_MAIN==22063)||(AUSW_MAIN==22023)||(AUSW_MAIN==22043)||(AUSW_MAIN==22044)||(AUSW_MAIN==22011))
					{
					tree_up(iK_220_IPS_TERMOKOMPENSAT_IB,0,0,0);
		     		
					}

				else
				tree_up(iK_220,0,0,0);
				#endif
				#ifdef UKU_TELECORE2015
				tree_up(iK_TELECORE,0,0,0);
				#endif
				#ifdef UKU_TELECORE2017
				tree_up(iK_TELECORE,0,0,0);
				#endif
				#ifdef IPS_SGEP_GAZPROM
				tree_up(iK_IPS_SGEP_GAZPROM,0,0,0);
				#endif
				#ifdef UKU_FSO
				tree_up(iK_FSO,0,0,0);
				#endif
				show_mess(	"Включите авт-ты СЕТЬ",
 							"  БАТАРЕЯ,НАГРУЗКА  ",
 							"   Установите ток   ",
 							"   нагрузки 4-10А   ",3000);
				
				}
			else 
				{
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}
			} 
	
		else	if(ind==iAusw_prl)
			{
	     	if(tempU==PAROL_AUSW) 
				{
				tree_down(0,0);
				tree_up(iAusw_set,1,0,0);
				default_temp=10;
				ret(0);
				}
			else 
				{
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}
			} 	
			
		else	if(ind==iSet_st_prl)
			{
	     	if(tempU==PAROL_DEFAULT) 
				{
	//			ind=iDefault;
				sub_ind=1;
				index_set=0;
				default_temp=10;
				}
			else 
				{
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}
			} 
						
		else if(ind==iPrltst)
			{
			if(tempU==PAROL_TST) 
				{
				tree_down(0,0);
				#ifdef UKU_GLONASS
				tree_up(iTst_GLONASS,0,0,0);
				#endif
				#ifdef UKU_3U
				tree_up(iTst_3U,0,0,0);
				#endif
				#ifdef UKU_RSTKM
				tree_up(iTst_RSTKM,0,0,0);
				#endif
				#ifdef UKU_KONTUR
				tree_up(iTst_KONTUR,0,0,0);
				#endif
				#ifdef UKU
				tree_up(iTst,0,0,0);
				#endif
				#ifdef UKU_6U
				tree_up(iTst_6U,0,0,0);
				#endif
				#ifdef UKU_220
				if(AUSW_MAIN==22035)
					{
					tree_up(iTst_220_380,0,0,0);
					}
				else
				tree_up(iTst_220,0,0,0);
				#endif
				#ifdef UKU_220_V2
				tree_up(iTst_220,0,0,0);
				#endif
				#ifdef UKU_220_IPS_TERMOKOMPENSAT
				tree_up(iTst_220_IPS_TERMOKOMPENSAT,0,0,0);
				#endif
				#ifdef UKU_TELECORE2015
				tree_up(iTst_TELECORE,0,0,0);
				#endif
				#ifdef UKU_TELECORE2017
				tree_up(iTst_TELECORE,0,0,0);
				#endif
				#ifdef IPS_SGEP_GAZPROM
				tree_up(iTst_IPS_SGEP_GAZPROM,0,0,0);
				#endif
				#ifdef UKU_FSO
				tree_up(iTst_FSO,0,0,0);
				#endif												
				tst_state[0]=tstOFF;
				tst_state[1]=tstOFF;
				tst_state[2]=tstOFF;
				tst_state[3]=tstOFF;
				tst_state[4]=tstOFF;
				tst_state[5]=tstOFF;
				tst_state[6]=tstOFF;
				tst_state[7]=tstOFF;
				tst_state[9]=tstOFF;
				tst_state[10]=(enum_tst_state)0;
				ret(10000);				


				}
	  		else 
				{
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}
			}
			
		else if(ind==iPrl_Def_220_IPS_TERMOKOMPENSAT)
			{
			if(tempU==PAROL_DEF) 
				{
				//char temp;
				//temp=sub_ind1;
				tree_down(0,0);
				tree_up(iDef_220_IPS_TERMOKOMPENSAT,0,0,0);
				ret(1000);
				default_temp=10;
				}
	  		else 
				{	
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}
			}
		else if(ind==iSpc_prl_ke)
			{
			if(tempU==PAROL_KE) 
				{
				char temp;
				temp=sub_ind1;
				tree_down(0,0);
				tree_up(iKe,0,0,temp);
				ret(1000);
				}
	  		else 
				{	
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}
			}
		else if(ind==iSpc_prl_vz)
			{
			if(tempU==PAROL_VZ) 
				{
				tree_down(0,0);
				tree_up(iVz,0,0,0);
				ret(1000);
				}
	  		else 
				{
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}     	          
			}
		else if(ind==iPrlVZ1)
			{
			ret(0);
			if(tempU==PAROL_VZ1) 
				{
				if(vz1_start()==0)
					{
		          	tree_down(0,0);
	    	     	show_mess(	"   Уравнительный    ",
	          					"       заряд        ",
	          					"   не может быть    ",
	          					"     включен!!!     ",1000);
					}
				else 
					{
					tree_down(0,0);
					uz_mem_hndl(1);
					}
				}
	  		else 
				{	
		     	tree_down(0,0);
	    		show_mess(	"                    ",
	          				"       Пароль       ",
	          				"     неверный!!!    ",
	          				"                    ",1000);
				}
			}
		else if(ind==iPrlVZ2)
			{
			ret(0);
			if(tempU==PAROL_VZ2) 
				{
				if(vz2_start()==0)
					{
		          	tree_down(0,0);
	    	     	show_mess(	"    Формовочный     ",
	          					"       заряд        ",
	          					"   не может быть    ",
	          					"     включен!!!     ",1000);
					}
				else 
					{
					tree_down(0,0);
					fz_mem_hndl(1);
					}
				}
	  		else 
				{	
		     	tree_down(0,0);
	    		show_mess(	"                    ",
	          				"       Пароль       ",
	          				"     неверный!!!    ",
	          				"                    ",1000);
				}
			}
		else if(ind==iLog_reset_prl)
			{
			if(tempU==PAROL_LOG_RESET) 
				{
				tree_down(0,0);
				lc640_write(CNT_EVENT_LOG,0);
				lc640_write(PTR_EVENT_LOG,0);
				tree_down(0,0);
				avar_ind_stat=0;
				avar_stat=0;
				avar_stat_old=0;
	    	    show_mess("                    ",
	          			"   Журнал событий   ",
	          			"      очищен!!!     ",
	          			"                    ",1000);
				//ret(1000);
				}
	  		else 
				{
		          tree_down(0,0);
	    	          show_mess("                    ",
	          			"       Пароль       ",
	          			"     неверный!!!    ",
	          			"                    ",1000);
				}  
			}
		}
	}
	
else if(ind==iSet_220_IPS_TERMOKOMPENSAT)
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		if(sub_ind==2)
			{
			index_set=1;
			}
		if(sub_ind==3)
			{
			sub_ind=4;
			index_set=3;
			}
		if(sub_ind==8)index_set=7;
		if(sub_ind==9)sub_ind=10;
		if(sub_ind==22)index_set=21;
		if(sub_ind==23)sub_ind=24;
		if(sub_ind==25)index_set=24;
		if(sub_ind==26)sub_ind=27;
		if(sub_ind==27)index_set=26;
		if(sub_ind==28)sub_ind=29;
		if(sub_ind==33)index_set=32;
		if(sub_ind==34)sub_ind=35;
		if(sub_ind==37)index_set=36;
		if(sub_ind==38)sub_ind=39;
		if(sub_ind==41)index_set=40;
		if(sub_ind==42)sub_ind=43;
		if(sub_ind==43)index_set=42;
		if(sub_ind==44)sub_ind=45;
		if(sub_ind==50)index_set=49;//o_12
		if(sub_ind==51)sub_ind=52; //o_12
		gran_char(&sub_ind,0,54); //o_12
		//gran_char(&sub_ind,0,56+(num_rki!=0)+(num_net_in!=0));
		}
	else if(but==butU)
		{
		sub_ind--;
		if(sub_ind==3)
			{
			sub_ind=2;
			}
		if(sub_ind==9)
			{
			sub_ind=8;
			}
		if(sub_ind==10)
			{
			sub_ind=8;
			} 
        if(sub_ind==23)
        	{
            sub_ind=22;
		    }
        if(sub_ind==26)
        	{
            sub_ind=25;
		    }
        if(sub_ind==28)
        	{
            sub_ind=27;
		    }

        if(sub_ind==34)
        	{
            sub_ind=33;
		    }
        if(sub_ind==38)
        	{
            sub_ind=37;
		    }
		if(sub_ind==42)sub_ind=41;
		if(sub_ind==44)sub_ind=43;
		if(sub_ind==51)sub_ind=50; //o_12
		gran_char(&sub_ind,0,54); //o_12
		//gran_char(&sub_ind,0,54+(num_rki!=0)+(num_net_in!=0));
		}
	else if(but==butD_)
		{
		sub_ind=53;
		//sub_ind=53+(num_rki!=0)+(num_net_in!=0); // oleg_start было 51
		}

	else if(but==butU_)
		{
		sub_ind=0;
		}

	else if(but==butLR_)
		{
		lc640_write_int(EE_SPEED_CHRG_CURR,20);
		lc640_write_int(EE_SPEED_CHRG_VOLT,2400);
		lc640_write_int(EE_SPEED_CHRG_TIME,1);
		lc640_write_int(EE_SPEED_CHRG_D_U,50);
		lc640_write_int(EE_SPEED_CHRG_AVT_EN,0);
		lc640_write_int(EE_SPEED_CHRG_BLOCK_SRC,1);
		lc640_write_int(EE_SPEED_CHRG_BLOCK_LOG,1);
		lc640_write_int(EE_AUSW_MAIN_NUMBER,20000);
		}
		
	else if(sub_ind==0)
	     {
	     if(but==butE)
	          {
	          tree_up(iPrl_Def_220_IPS_TERMOKOMPENSAT,0,0,0);
			  parol_init();
			  ret(50);
	          }
	     }	
	
     else if(sub_ind==1)
		{
		if(but==butE)
		     {
		     tree_up(iSet_T,0,0,0);
		     ret(1000);
		     phase=0;
		     }
		}	
     else if(sub_ind==2)
		{
		if(but==butE)
		     {
		     tree_up(iSet_T_avt,0,0,0);
		     ret(1000);
		     phase=0;
		     }
		}					 
     else if(sub_ind==4)
		{
		if(but==butE)
		     {
		     tree_up(iStr_220_IPS_TERMOKOMPENSAT,0,0,0);
		     ret(1000);
		     index_set=0;
 		     }
		}	
	else if(sub_ind==5)
		{
		if(but==butE)
		    {
			tree_up(iSet_bat_point,0,0,0); 
			ret(1000);
			}
		}
	
	else if(sub_ind==7)
		{
		if(ZV_ON)ZV_ON=0;
		else ZV_ON=1;
		lc640_write_int(EE_ZV_ON,ZV_ON);
		speed=1;
		}	
	
	else if(sub_ind==8)
		{
		if(AV_OFF_AVT)AV_OFF_AVT=0;
		else AV_OFF_AVT=1;
		lc640_write_int(EE_AV_OFF_AVT,AV_OFF_AVT);
		speed=1;
		}	

	else if(sub_ind==10)
		{
		if(but==butE)
			{
			tree_up(iApv,0,0,0);
			ret(1000);
			}
		}	

	else if(sub_ind==11)
	     {
		if(PAR)PAR=0;
		else PAR=1;
	     lc640_write_int(EE_PAR,PAR);
	     speed=1;
	     }


	                    	     	
	else if(sub_ind==12)
	     {
	     if(but==butR)UMAX++;
	     else if(but==butR_)UMAX+=10;
	     else if(but==butL)UMAX--;
	     else if(but==butL_)UMAX-=10;

	     gran(&UMAX,10,6000);

	     lc640_write_int(EE_UMAX,UMAX);
	     speed=1;
	     }
	else if(sub_ind==13)
	     {
	     if(but==butL)DU++;
	     else if(but==butL_)DU+=10;
	     else if(but==butR)DU--;
	     else if(but==butR_)DU-=10;
	     gran(&DU,50,UB20-10);
	     lc640_write_int(EE_DU,DU);
	     speed=1;
	     }	     

	
	else if(sub_ind==14)
	     {
	     if(but==butR)UMN++;
	     else if(but==butR_)UMN+=10;
	     else if(but==butL)UMN--;
	     else if(but==butL_)UMN-=10;
	     gran(&UMN,1,350);
	     lc640_write_int(EE_UMN,UMN);
	     speed=1;
	     }	

 	else if(sub_ind==15)
	     {
	     if(but==butR)UMAXN++;
	     else if(but==butR_)UMAXN+=10;
	     else if(but==butL)UMAXN--;
	     else if(but==butL_)UMAXN-=10;
	     gran(&UMAXN,1,300);
	     lc640_write_int(EE_UMAXN,UMAXN);
	     speed=1;
	     }

	else if(sub_ind==16)
	     {
	     if(but==butR)IMAX++;
	     else if(but==butR_)IMAX+=10;
	     else if(but==butL)IMAX--;
	     else if(but==butL_)IMAX-=10;
		gran(&IMAX,10,1000);
	     lc640_write_int(EE_IMAX,IMAX);
	     speed=1;
	     }		
	     
	else if(sub_ind==17)
	     {
	     if(but==butR)IMIN++;
	     else if(but==butR_)IMIN+=10;
	     else if(but==butL)IMIN--;
	     else if(but==butL_)IMIN-=10;
	     gran(&IMIN,1,IMAX-10);
	     lc640_write_int(EE_IMIN,IMIN);
	     speed=1;
	     }
	

			     
	else if(sub_ind==18)
		{
		if ((but==butR)||(but==butR_))TZAS++;
		if ((but==butL)||(but==butL_))TZAS--;
		gran(&TZAS,0,3);
		lc640_write_int(EE_TZAS,TZAS);
		speed=1; 
		}	
					       	        
	else if(sub_ind==19)
	     {
	     if(but==butR)TMAX++;
	     else if(but==butR_)TMAX+=2;
	     else if(but==butL)TMAX--;
	     else if(but==butL_)TMAX-=2;
	     gran(&TMAX,10,100);
	     lc640_write_int(EE_TMAX,TMAX);
	     speed=1;
	     }	
	
	else if(sub_ind==20)
	     {
	     if(but==butR)TSIGN++;
	     else if(but==butR_)TSIGN+=2;
	     else if(but==butL)TSIGN--;
	     else if(but==butL_)TSIGN-=2;
	     gran(&TSIGN,10,100);
	     lc640_write_int(EE_TSIGN,TSIGN);
	     speed=1;
	     }	     

	
     	     	     		     	     
    else if(sub_ind==21)
		{
		if(but==butE)
		     {
		     tree_up(iExt_set_3U,0,0,0);
		     ret(1000);
		     }
		}

	else if(sub_ind==22)
	    {
		if(but==butE) 
			{
		    tree_up(iOut_volt_contr,0,0,0);
		    ret(1000);
		    }	     
	    }

	else if(sub_ind==24)
	    {
	    if ((but==butR)||(but==butR_))TERMOKOMPENS=1;
		if ((but==butL)||(but==butL_))TERMOKOMPENS=0;
		lc640_write_int(EE_TERMOKOMP,TERMOKOMPENS);
	    speed=0;
	    }


  	else if(sub_ind==25)
	     {
	     if(but==butR)FORVARDBPSCHHOUR++;
	     else if(but==butR_)FORVARDBPSCHHOUR+=2;
	     else if(but==butL)FORVARDBPSCHHOUR--;
	     else if(but==butL_)FORVARDBPSCHHOUR-=2;
	     gran(&FORVARDBPSCHHOUR,0,500);
	     lc640_write_int(EE_FORVARDBPSCHHOUR,FORVARDBPSCHHOUR);
	     numOfForvardBps_init();
		speed=1;
	     }

				
	else if(sub_ind==27)
		{
		if(but==butE)
		    {		
			tree_up(iAvt_comm_set,0,0,0);
			parol_init();
			ret(50);
			}						
		} 

	else if(sub_ind==29)
		{
		if(but==butE)
		    {		
			tree_up(iDop_rele_set,0,0,0);
			parol_init();
			ret(50);
			}						
		}
	else if(sub_ind==30)
		{
		if(but==butE)
		    {		
			tree_up(iBlok_ips_set,0,0,0);
			parol_init();
			ret(50);
			}						
		}
	else if(sub_ind==31)
		{
		if(but==butR)AUSW_MAIN_NUMBER++;
		else if(but==butR_)AUSW_MAIN_NUMBER+=20;
		else if(but==butL)AUSW_MAIN_NUMBER--;
		else if(but==butL_)AUSW_MAIN_NUMBER-=20;
		else if(but==butEL_)AUSW_MAIN_NUMBER=15000;
		if(AUSW_MAIN_NUMBER<20000)AUSW_MAIN_NUMBER=100000;
		if(AUSW_MAIN_NUMBER>100000)AUSW_MAIN_NUMBER=20000;
		lc640_write_int(EE_AUSW_MAIN_NUMBER,(short)(AUSW_MAIN_NUMBER&0x0000ffffUL));
		lc640_write_int(EE_AUSW_MAIN_NUMBER+2,(short)((AUSW_MAIN_NUMBER&0xffff0000UL)>>16UL));
		speed=1;
		}         
  	else if(sub_ind==32)
		{
		if((but==butR)||(but==butR_))
			{
			MODBUS_ADRESS++;
			gran(&MODBUS_ADRESS,1,247);
			lc640_write_int(EE_MODBUS_ADRESS,MODBUS_ADRESS);
			speed=1;
			}

		else if((but==butL)||(but==butL_))
			{
			MODBUS_ADRESS--;
			gran(&MODBUS_ADRESS,1,247);
			lc640_write_int(EE_MODBUS_ADRESS,MODBUS_ADRESS);
			speed=1;
			}
		}

     else if(sub_ind==33)
	     {
	     if((but==butR)||(but==butR_))
	     	{
			if(MODBUS_BAUDRATE==120)MODBUS_BAUDRATE=240;
			else if(MODBUS_BAUDRATE==240)MODBUS_BAUDRATE=480;
	     	else if(MODBUS_BAUDRATE==480)MODBUS_BAUDRATE=960;
			else if(MODBUS_BAUDRATE==960)MODBUS_BAUDRATE=1920;
			else if(MODBUS_BAUDRATE==1920)MODBUS_BAUDRATE=3840;
			else if(MODBUS_BAUDRATE==3840)MODBUS_BAUDRATE=5760;
			//else if(MODBUS_BAUDRATE==3840)MODBUS_BAUDRATE=5760;
			else if(MODBUS_BAUDRATE==5760)MODBUS_BAUDRATE=11520;
			else MODBUS_BAUDRATE=120;
	     	gran(&MODBUS_BAUDRATE,120,11520);
	     	lc640_write_int(EE_MODBUS_BAUDRATE,MODBUS_BAUDRATE);
			modbus_uart_init((uint32_t)(MODBUS_BAUDRATE*10UL));
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
			if(MODBUS_BAUDRATE==120)MODBUS_BAUDRATE=11520;
			else if(MODBUS_BAUDRATE==240)MODBUS_BAUDRATE=120;
	     	else if(MODBUS_BAUDRATE==480)MODBUS_BAUDRATE=240;
			else if(MODBUS_BAUDRATE==960)MODBUS_BAUDRATE=480;
			else if(MODBUS_BAUDRATE==1920)MODBUS_BAUDRATE=960;
			else if(MODBUS_BAUDRATE==3840)MODBUS_BAUDRATE=1920;
			//else if(MODBUS_BAUDRATE==3840)MODBUS_BAUDRATE=3840;
			else if(MODBUS_BAUDRATE==5760)MODBUS_BAUDRATE=3840;
			else MODBUS_BAUDRATE=5760;
	     	gran(&MODBUS_BAUDRATE,120,11520);
	     	lc640_write_int(EE_MODBUS_BAUDRATE,MODBUS_BAUDRATE);
			modbus_uart_init((uint32_t)(MODBUS_BAUDRATE*10UL));
	     	}
          }
/*     else if(sub_ind==35)
	     {
	     if((but==butR)||(but==butR_))
	     	{
			if(MODBUS_PARITY==0)MODBUS_PARITY=1;
			else if(MODBUS_PARITY==1)MODBUS_PARITY=2;
	     	else MODBUS_PARITY=0;
	     	gran(&MODBUS_PARITY,0,2);
	     	lc640_write_int(EE_MODBUS_PARITY,MODBUS_PARITY);
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
			if(MODBUS_PARITY==0)MODBUS_PARITY=2;
			else if(MODBUS_PARITY==1)MODBUS_PARITY=0;
	     	else MODBUS_PARITY=1;
	     	gran(&MODBUS_PARITY,0,2);
	     	lc640_write_int(EE_MODBUS_PARITY,MODBUS_PARITY);
	     	}
          }*/
  	else if(sub_ind==36)
		{
		if(but==butE) 
		     {
		     tree_up(iLan_set,0,0,0);
		     ret(1000);
		     }
		}
	else if(sub_ind==37)
		{
		if(but==butR)		TVENTMAX=((TVENTMAX/100)+1)*100;
		else if(but==butR_)	TVENTMAX=((TVENTMAX/100)+1)*100;
		else if(but==butL)	TVENTMAX=((TVENTMAX/100)-1)*100;
		else if(but==butL_)	TVENTMAX=((TVENTMAX/100)-1)*100;
		//else if(but==butE_)	TVENTMAX=1500;
		gran(&TVENTMAX,1,6000);
		if(but==butE_)	TVENTMAX=0;
		lc640_write_int(EE_TVENTMAX,TVENTMAX);
		speed=1;
		}
	else if(sub_ind==39)
		{
		if(but==butE) 
			{
			tree_up(iIps_Curr_Avg_Set,0,0,0);
			ret(1000);
			}	     
		}		    

	else if(sub_ind==40)
	     {
	     if(but==butR)PWM_START++;
	     else if(but==butR_)PWM_START+=10;
	     else if(but==butL)PWM_START--;
	     else if(but==butL_)PWM_START-=10;
		gran(&PWM_START,10,100);
	     lc640_write_int(EE_PWM_START,PWM_START);
	     speed=1;
	     }   

	else if(sub_ind==41)
		{
		if(but==butR)KB_ALGORITM++;
		else if(but==butR_)KB_ALGORITM++;
		else if(but==butL)KB_ALGORITM--;
		else if(but==butL_)KB_ALGORITM--;
		gran(&KB_ALGORITM,1,3);
		lc640_write_int(EE_KB_ALGORITM,KB_ALGORITM);
		speed=1;
		} 

	else if(sub_ind==43)
		{
		if(but==butR)REG_SPEED++;
		else if(but==butR_)REG_SPEED++;
		else if(but==butL)REG_SPEED--;
		else if(but==butL_)REG_SPEED--;
		gran(&REG_SPEED,1,5);
		lc640_write_int(EE_REG_SPEED,REG_SPEED);
		speed=1;
		}
	else if(sub_ind==45)
		{
		if((but==butE) && (NUMBDR))
			{
			tree_up(iRele_set,0,0,0);
			ret(1000);
			}	     
		}

	else if(sub_ind==46)
		{
		if(num_rki) 
			{ 
			tree_up(iSetRKI,0,0,0);
			ret(1000);
			}
		}
	else if(sub_ind==47)
		{
		if(num_net_in) 
			{ 
			tree_up(iSetNetIn,0,0,0); 
			ret(1000);
			}
		}
	//o_12_s
	else if(sub_ind==48)
		{
		if(NUMLVBD) 
			{ 
			tree_up(iSetLVBD,0,0,0); 
			ret(1000);
			}
		}
	else if(sub_ind==49)
		{
		if(NUMENMV) 
			{ 
			tree_up(iSetENMV,0,0,0); 
			ret(1000);
			}
		}
	//o_12_e
	else if(sub_ind==50) //o_12
		{
		if(SMART_SPC)SMART_SPC=0;
		else SMART_SPC=1;
		lc640_write_int(EE_SMART_SPC,SMART_SPC);
		speed=1;
		}

	else if(sub_ind==52) //o_12
		{
		if(but==butE)
		    {	
			tree_up(iBNS_set,0,0,0);
			ret(50);

			}						
		}

	else if((sub_ind==53) || (sub_ind==6)) //o_12
		{
		if(but==butE)
		     {
		     tree_down(0,0);
		     ret(0);
		     }
		}

	else if(sub_ind==54) //o_12
		{
		if(but==butE)
		    {	
			tree_up(iK_prl,0,0,0);
			parol_init();
			ret(50);

			}						
		}
     } 

else if (ind==iDef_220_IPS_TERMOKOMPENSAT)
	{
	simax=8;
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,simax);
		}
	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,simax);
		}
	else if(but==butD_)
		{
		sub_ind=simax;
		}
	
	else if(but==butE)
		{
		if(sub_ind==0)
			{
			def_ips_set(220);
			//lc640_write_int(EE_DU,2315-1850);
			lc640_write_int(EE_U_AVT,2200);
			lc640_write_int(EE_IZMAX,50);
			//lc640_write_int(EE_IMAX,12);
			//lc640_write_int(EE_IMIN,8);
			lc640_write_int(EE_AUSW_MAIN,22043);
			lc640_write_int(EE_NUMIST,3);

			lc640_write_int(EE_PAR,0);
			//lc640_write_int(EE_UMAX,2550);
			lc640_write_int(EE_DU,2315-1110);
			lc640_write_int(EE_UB0,2397);
			lc640_write_int(EE_UB20,2314);
			//lc640_write_int(EE_IZMAX,20);
			lc640_write_int(EE_UVZ,2346);
			lc640_write_int(EE_UBM_AV,0);
			lc640_write_int(EE_U_OUT_KONTR_MAX,2420);
			lc640_write_int(EE_U_OUT_KONTR_MIN,2200);
			lc640_write_int(EE_U_OUT_KONTR_DELAY,10);

			}
		else if(sub_ind==1)
			{
			def_ips_set(220);
			//lc640_write_int(EE_DU,2315-1850);
			lc640_write_int(EE_U_AVT,2200);
			lc640_write_int(EE_IZMAX,50);
			//lc640_write_int(EE_IMAX,12);
			//lc640_write_int(EE_IMIN,8);
			lc640_write_int(EE_AUSW_MAIN,22044);
			lc640_write_int(EE_NUMIST,3);

			lc640_write_int(EE_PAR,0);
			//lc640_write_int(EE_UMAX,2550);
			lc640_write_int(EE_DU,2315-1110);
			lc640_write_int(EE_UB0,2397);
			lc640_write_int(EE_UB20,2314);
			//lc640_write_int(EE_IZMAX,20);
			lc640_write_int(EE_UVZ,2346);
			lc640_write_int(EE_UBM_AV,0);
			lc640_write_int(EE_U_OUT_KONTR_MAX,2420);
			lc640_write_int(EE_U_OUT_KONTR_MIN,2200);
			lc640_write_int(EE_U_OUT_KONTR_DELAY,10);
			}
		else if(sub_ind==2)
			{
			def_ips_set(220);
			lc640_write_int(EE_DU,2315-1850);
			lc640_write_int(EE_U_AVT,2200);
			//lc640_write_int(EE_IZMAX,50);
			lc640_write_int(EE_AUSW_MAIN,22011);
			lc640_write_int(EE_NUMIST,2);
			lc640_write_int(EE_TERMOKOMP,1);
			//lc640_write_int(EE_IMAX,30);
		     //lc640_write_int(EE_IMIN,24);
			//lc640_write_int(EE_UMAX,2450);
	/*		}
		else if(sub_ind==3)
			{ */
		//	def_ips_set(220);
			//lc640_write_int(EE_DU,2315-1850);
		//	lc640_write_int(EE_U_AVT,2200);
			//lc640_write_int(EE_IZMAX,10);
			//lc640_write_int(EE_IMAX,30);
		//	lc640_write_int(EE_IMIN,24);
			//lc640_write_int(EE_AUSW_MAIN,22023);
			lc640_write_int(EE_NUMIST,2);

			lc640_write_int(EE_PAR,0);
			lc640_write_int(EE_UMAX,2550);
			lc640_write_int(EE_DU,2315-1110);
			lc640_write_int(EE_UB0,2397);
			lc640_write_int(EE_UB20,2314);
			lc640_write_int(EE_IZMAX,50);
			lc640_write_int(EE_UVZ,2440);
			lc640_write_int(EE_UBM_AV,0);
			lc640_write_int(EE_UMAX,2450);
			lc640_write_int(EE_U_OUT_KONTR_MAX,2420);
			lc640_write_int(EE_U_OUT_KONTR_MIN,2200);
			lc640_write_int(EE_U_OUT_KONTR_DELAY,10);

			}
		else if(sub_ind==3)
			{
			def_ips_set(110);
			//lc640_write_int(EE_DU,2315-1850);
			//lc640_write_int(EE_U_AVT,2200);
			//lc640_write_int(EE_IZMAX,50);
			//lc640_write_int(EE_IMAX,12);
			//lc640_write_int(EE_IMIN,8);
			lc640_write_int(EE_AUSW_MAIN,22043);
			//lc640_write_int(EE_NUMIST,3);

			//lc640_write_int(EE_PAR,0);
			//lc640_write_int(EE_UMAX,2550);
			//lc640_write_int(EE_DU,2315-1110);
			//lc640_write_int(EE_UB0,2397);
			//lc640_write_int(EE_UB20,2314);
			//lc640_write_int(EE_IZMAX,20);
			//lc640_write_int(EE_UVZ,2346);
			//lc640_write_int(EE_UBM_AV,0);
			//lc640_write_int(EE_U_OUT_KONTR_MAX,2420);
			//lc640_write_int(EE_U_OUT_KONTR_MIN,2200);

			}
		else if(sub_ind==4)
			{
			def_ips_set(220);
			//lc640_write_int(EE_DU,2315-1850);
			lc640_write_int(EE_U_AVT,2200);
			//lc640_write_int(EE_IZMAX,50);
			lc640_write_int(EE_AUSW_MAIN,22018);
			lc640_write_int(EE_NUMIST,2);
			lc640_write_int(EE_TERMOKOMP,1);
			//lc640_write_int(EE_IMAX,30);
		     //lc640_write_int(EE_IMIN,24);
			//lc640_write_int(EE_UMAX,2450);
	/*		}
		else if(sub_ind==3)
			{ */
		//	def_ips_set(220);
			//lc640_write_int(EE_DU,2315-1850);
		//	lc640_write_int(EE_U_AVT,2200);
			//lc640_write_int(EE_IZMAX,10);
			//lc640_write_int(EE_IMAX,30);
		//	lc640_write_int(EE_IMIN,24);
			//lc640_write_int(EE_AUSW_MAIN,22023);
			lc640_write_int(EE_NUMIST,2);

			lc640_write_int(EE_PAR,0);
			lc640_write_int(EE_UMAX,2700);
			lc640_write_int(EE_DU,2450-1200);
			lc640_write_int(EE_UB0,2590);
			lc640_write_int(EE_UB20,2450);
			lc640_write_int(EE_IZMAX,50);
			lc640_write_int(EE_UVZ,2590);
			lc640_write_int(EE_UBM_AV,0);
			//lc640_write_int(EE_UMAX,2450);
			lc640_write_int(EE_U_OUT_KONTR_MAX,2420);
			lc640_write_int(EE_U_OUT_KONTR_MIN,2200);
			lc640_write_int(EE_U_OUT_KONTR_DELAY,10);

			}
		else if(sub_ind==5)
			{
			//def_sgep_ips_set(17);
			}
		else if(sub_ind==6)
			{
			//def_sgep_ips_set(18);
			}
		else if(sub_ind==7)
			{
			//def_sgep_ips_set(20);
			}
		else if(sub_ind==simax)
			{
			tree_down(0,0);
			}
		default_temp=sub_ind;	
		}
     }
	
else if(ind==iSet_T)
	{
	short temp;
	char bTIME_CHANGED=0;
	char bDATE_CHANGED=0;
	if(but==butR)
		{
		sub_ind++;
		gran_char(&sub_ind,0,5);
		}
	else if(but==butL)
		{
		sub_ind--;
		gran_char(&sub_ind,0,5);
		}
	else if(but==butE)
		{
		tree_down(0,0);
		}	
	else if(sub_ind==0)
	     {			    
	     temp=RTC_HOUR;
	     if((but==butU)||(but==butU_))
	          {
	          temp++;
	          gran_ring(&temp,0,23);
			RTC_HOUR=temp;
			bTIME_CHANGED=1;
	          }
          else if((but==butD)||(but==butD_))
	          {
	          temp--;
	          gran_ring(&temp,0,23);
	          RTC_HOUR=temp;
			bTIME_CHANGED=1;
	          }	
	     speed=1;               
	     }
     else if(sub_ind==1)
	     {
	     temp=RTC_MIN;
	     if((but==butU)||(but==butU_))
	          {
	          temp++;
	          gran_ring(&temp,0,59);
	          RTC_MIN=temp;
			bTIME_CHANGED=1;
	          }
          else if((but==butD)||(but==butD_))
	          {
	          temp--;
	          gran_ring(&temp,0,59);
	          RTC_MIN=temp;
			bTIME_CHANGED=1;
	          }	
	     speed=1;               
	     }
     else if(sub_ind==2)
	     {				  
	     temp=RTC_SEC;
	     if((but==butU)||(but==butU_))
	          {
	          temp=0;
	          gran_ring(&temp,0,59);
	          RTC_SEC=temp;
			bTIME_CHANGED=1;
	          }
          else if((but==butD)||(but==butD_))
	          {
	          temp=0;
	          gran_ring(&temp,0,59);
	          RTC_SEC=temp;
			bTIME_CHANGED=1;
	          }	
	     speed=1;               
	     }

     else if(sub_ind==3)
	     {
	     temp=RTC_DAY;
	     if((but==butU)||(but==butU_))
	          {
	          temp++;
	          gran_ring(&temp,1,31);
	          RTC_DAY=temp;
			bDATE_CHANGED=1;
	          }
          else if((but==butD)||(but==butD_))
	          {
	          temp--;
	          gran_ring(&temp,1,31);
	          RTC_DAY=temp;
			bDATE_CHANGED=1;
	          }	
	     speed=1;               
	     }
     else if(sub_ind==4)
	     {
	     temp=RTC_MONTH;
	     if((but==butU)||(but==butU_))
	          {
	          temp++;
	          gran_ring(&temp,1,12);
	          RTC_MONTH=temp;
			bDATE_CHANGED=1;
	          }
          else if((but==butD)||(but==butD_))
	          {
	          temp--;
	          gran_ring(&temp,1,12);
	          RTC_MONTH=temp;
			bDATE_CHANGED=1;
	          }	
	     speed=1;               
	     }	  
     else if(sub_ind==5)
	     {
	     temp=RTC_YEAR;
	     if((but==butU)||(but==butU_))
	          {
	          temp++;
	          gran_ring(&temp,0,99);
	          RTC_YEAR=temp;
			bDATE_CHANGED=1;
	          }
          else if((but==butD)||(but==butD_))
	          {
	          temp--;
	          gran_ring(&temp,0,99);
	          RTC_YEAR=temp;
			bDATE_CHANGED=1;
	          }	
	     speed=1;               
	     }
	if(bTIME_CHANGED)
		{
		uint32_t temp32;
		temp32=(RTC_HOUR*3600U)+(RTC_MIN*60U)+RTC_SEC;
		rcu_periph_clock_enable(RCU_BKPI);
		rcu_periph_clock_enable(RCU_PMU);
		pmu_backup_write_enable();
		rtc_lwoff_wait();
		rtc_counter_set(temp32);
		rtc_lwoff_wait();
		pmu_backup_write_disable();
		rcu_periph_clock_disable(RCU_BKPI);
		rcu_periph_clock_disable(RCU_PMU);
		}
	if(bDATE_CHANGED)
		{
		rcu_periph_clock_enable(RCU_BKPI);
		rcu_periph_clock_enable(RCU_PMU);
		pmu_backup_write_enable();
		bkp_data_write(DAY_IN_RTC,RTC_DAY);
		bkp_data_write(MONTH_IN_RTC,RTC_MONTH);
		bkp_data_write(YEAR_IN_RTC,RTC_YEAR);
		pmu_backup_write_disable();
		rcu_periph_clock_disable(RCU_BKPI);
		rcu_periph_clock_disable(RCU_PMU);
		}		
	}
	
else if(ind==iStr_220_IPS_TERMOKOMPENSAT)
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,10);
		}
	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,10);
		}
	else if(but==butD_)
		{
		sub_ind=10;	
		}
     else if(sub_ind==0)
		{
	     if((but==butR)||(but==butR_))
	     	{
	     	NUMBAT++;
	     	gran(&NUMBAT,0,2);
	     	lc640_write_int(EE_NUMBAT,NUMBAT);

			lc640_write_int(EE_BAT1_ZAR_CNT,100);
			bat_hndl_zvu_init[0]=0;
			if(NUMBAT>1)
				{
				lc640_write_int(EE_BAT2_ZAR_CNT,100);
				bat_hndl_zvu_init[1]=0;
				}
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
	     	NUMBAT--;
	     	gran(&NUMBAT,0,2);
	     	lc640_write_int(EE_NUMBAT,NUMBAT);

	     	}
		}						
     else if(sub_ind==1)
	     {
	     if((but==butR)||(but==butR_))
	     	{
	     	NUMIST++;
	     	gran(&NUMIST,0,32);
	     	lc640_write_int(EE_NUMIST,NUMIST);
			numOfForvardBps_init();
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
	     	NUMIST--;
	     	gran(&NUMIST,0,32);
	     	lc640_write_int(EE_NUMIST,NUMIST);
			numOfForvardBps_init();
	     	}
          }	
          
     else if(sub_ind==2)
	     {
	     if((but==butR)||(but==butR_))
	     	{
	     	NUMDT++;
	     	gran(&NUMDT,0,3);
	     	lc640_write_int(EE_NUMDT,NUMDT);
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
	     	NUMDT--;
	     	gran(&NUMDT,0,3);
	     	lc640_write_int(EE_NUMDT,NUMDT);
	     	}
          }	

     else if(sub_ind==3)
	     {
	     if((but==butR)||(but==butR_))
	     	{
	     	NUMMAKB++;
			if(NUMMAKB==1)NUMMAKB++;
			if(NUMMAKB==3)NUMMAKB++;
	     	gran(&NUMMAKB,0,4);
	     	lc640_write_int(EE_NUMMAKB,NUMMAKB);
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
	     	NUMMAKB--;
			if(NUMMAKB==1)NUMMAKB--;
			if(NUMMAKB==3)NUMMAKB--;
	     	gran(&NUMMAKB,0,4);
	     	lc640_write_int(EE_NUMMAKB,NUMMAKB);
	     	}
          }
    else if(sub_ind==4)
	     {
	     if((but==butR)||(but==butR_))
	     	{
	     	NUMSK++;
	     	gran(&NUMSK,0,4);
	     	lc640_write_int(EE_NUMSK,NUMSK);
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
	     	NUMSK--;
	     	gran(&NUMSK,0,4);
	     	lc640_write_int(EE_NUMSK,NUMSK);
	     	}
		}
	else if(sub_ind==5)	
	     {
	     if(num_rki==0 && ((but==butR)||(but==butR_))) {num_rki=1; lc640_write_int(EE_NUM_RKI, num_rki);}
		 else if((but==butL)||(but==butL_)) {num_rki=0; lc640_write_int(EE_NUM_RKI, num_rki);}
         }
	else if(sub_ind==6)	
	     {
	     if(num_net_in==0 && ((but==butR)||(but==butR_))) {num_net_in=1; lc640_write_int(EE_NUM_NET_IN, num_net_in);}
		 else if((but==butL)||(but==butL_)) {num_net_in=0; lc640_write_int(EE_NUM_NET_IN, num_net_in);}
         }
    else if(sub_ind==7)
	     {
	     if((but==butR)||(but==butR_))
	     	{
	     	NUMBDR++;
	     	gran(&NUMBDR,0,1);
	     	lc640_write_int(EE_NUMBDR,NUMBDR);
	     	}
	     
	     else if((but==butL)||(but==butL_))
	     	{
	     	NUMBDR--;
	     	gran(&NUMBDR,0,1);
	     	lc640_write_int(EE_NUMBDR,NUMBDR);
	     	}
		}
	else if(sub_ind==8) 
		{
		if((but==butR)||(but==butR_))
			{
	     	if(NUMENMV>=8) NUMENMV=0; //o_12
			else ++NUMENMV;
	     	lc640_write_int(EE_NUMENMV,NUMENMV);
	     	}
	     
		else if((but==butL)||(but==butL_))
	     	{
	     	if(NUMENMV==0) NUMENMV=8; //o_12
			else --NUMENMV;	//o_12
	     	lc640_write_int(EE_NUMENMV,NUMENMV);
	     	}
		}				 		  			  			                 
	//o_12_s
	else if(sub_ind==9)	 
		{
		if((but==butR)||(but==butR_))
			{
	     	if(NUMLVBD) NUMLVBD=0;
			else NUMLVBD=1;
	     	lc640_write_int(EE_NUMLVBD,NUMLVBD);
	     	}
	     
		else if((but==butL)||(but==butL_))
	     	{
	     	if(NUMLVBD) NUMLVBD=0;
			else NUMLVBD=1;
	     	lc640_write_int(EE_NUMLVBD,NUMLVBD);
	     	}
		}
	 //o_12_e					 		  			  			                 
	else if(sub_ind==10) //o_12	 
		{
		if(but==butE)
			{
			tree_down(0,0);
			}
		}
	}
	
else if(ind==iSetNetIn){
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,7);

		}
	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,7);

		}
	else if(but==butR){
		if(sub_ind==0) command_net_in=1;
		else if(sub_ind==1) command_net_in=5;
		else if(sub_ind==2) command_net_in=9;
		else if(sub_ind==3) command_net_in=14;
		else if(sub_ind==4) command_net_in=63;
		else if(sub_ind==5) command_net_in=67;
		else if(sub_ind==6) command_net_in=71;
		net_in_zapros=2;//o_15
	}
	else if(but==butL){
		if(sub_ind==0) command_net_in=3;
		else if(sub_ind==1) command_net_in=7;
		else if(sub_ind==2) command_net_in=11;
		else if(sub_ind==3) command_net_in=13;
		else if(sub_ind==4) command_net_in=65;
		else if(sub_ind==5) command_net_in=69;
		else if(sub_ind==6) command_net_in=73;
		net_in_zapros=2;//o_15 
	}
	else if(but==butR_){
		if(sub_ind==0) command_net_in=2;
		else if(sub_ind==1) command_net_in=6;
		else if(sub_ind==2) command_net_in=10;
		else if(sub_ind==3) command_net_in=14;
		else if(sub_ind==4) command_net_in=64;
		else if(sub_ind==5) command_net_in=68;
		else if(sub_ind==6) command_net_in=72;
		net_in_zapros=2;//o_15
	}
	else if(but==butL_){
		if(sub_ind==0) command_net_in=4;
		else if(sub_ind==1) command_net_in=8;
		else if(sub_ind==2) command_net_in=12;
		else if(sub_ind==3) command_net_in=13;
		else if(sub_ind==4) command_net_in=66;
		else if(sub_ind==5) command_net_in=70;
		else if(sub_ind==6) command_net_in=74; 
		net_in_zapros=2;//o_15
	}
	
	else if(but==butE)
	     {
		 	if(sub_ind==7){
		 		tree_down(0,0); 
				ret(0);
			}	     
	     }
}
else if(ind==iK_RKI) // меню калибровки РКИ	 //rki_1_s
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,3);

		}
	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,3);
		}
	else if(but==butL){
		if(sub_ind==0) command_rki=31;
		if(sub_ind==2) command_rki=44; //u_rki
		rki_zapros=2; //o_15
	}
	else if(but==butL_){
		if(sub_ind==0) command_rki=32;
		rki_zapros=2; //o_15
	}
	else if(but==butR){
		if(sub_ind==0) command_rki=33;
		if(sub_ind==2) command_rki=45;  //u_rki
		rki_zapros=2; //o_15
	}
	else if(but==butR_){
		if(sub_ind==0) command_rki=34;
		rki_zapros=2; //o_15
	}
	else if(but==butE_)
	     {
		  	if(sub_ind==1) command_rki=35;
			ind=iK_MOST;
			ret(0);
		 }
	else if(but==butE)
	     {
		 	if(sub_ind==3){
		 		tree_down(0,0); 
				ret(0);
			}	     
	     }
} //rki_1_e
else if(ind==iSetRKI) // меню установки РКИ
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		if(type_rki==0) gran_char(&sub_ind,0,7);
		else if(type_rki==1) gran_char(&sub_ind,0,9);
		}
	else if(but==butU)
		{
		sub_ind--;
		if(type_rki==0) gran_char(&sub_ind,0,7);
		else if(type_rki==1) gran_char(&sub_ind,0,9);
		}
	else if(but==butL){
		if(sub_ind==0) command_rki=38;
		else if(sub_ind==1) command_rki=42;
		else if(sub_ind==2) command_rki=13;
		else if(sub_ind==3) command_rki=19;
		else if(sub_ind==4) command_rki=23;
		else if(sub_ind==5) command_rki=27;
		else if(sub_ind==6) command_rki=15;
		if(type_rki==1){
			if(sub_ind==7) command_rki=5;
			else if(sub_ind==8) command_rki=7;

		}
		rki_zapros=2; //o_15 
		
	}
	else if(but==butR){
		if(sub_ind==0) command_rki=36;
		else if(sub_ind==1) command_rki=40;
		else if(sub_ind==2) command_rki=14;
		else if(sub_ind==3) command_rki=20;
		else if(sub_ind==4) command_rki=24;
		else if(sub_ind==5) command_rki=28;
		else if(sub_ind==6) command_rki=16;
		if(type_rki==1){
			if(sub_ind==7) command_rki=6;
			else if(sub_ind==8) command_rki=8;			
		}
		rki_zapros=2; //o_15
		 
	}
	else if(but==butL_){
		if(sub_ind==0) command_rki=39;
		else if(sub_ind==1) command_rki=43;
		else if(sub_ind==3) command_rki=21;
		else if(sub_ind==4) command_rki=25;
		else if(sub_ind==5) command_rki=29;
		else if(sub_ind==6) command_rki=17;	  //o_10
		if(type_rki==1){
			if(sub_ind==7) command_rki=9;
			else if(sub_ind==8) command_rki=11;
		} 
		rki_zapros=2; //o_15
	}
	else if(but==butR_){
		if(sub_ind==0) command_rki=37;
		else if(sub_ind==1) command_rki=41;
		else if(sub_ind==3) command_rki=22;
		else if(sub_ind==4) command_rki=26;
		else if(sub_ind==5) command_rki=30;
		else if(sub_ind==6) command_rki=18;
		if(type_rki==1){
			if(sub_ind==7) command_rki=10;
			else if(sub_ind==8) command_rki=12; 
		}
		rki_zapros=2; //o_15
	}
	else if(but==butE)
	     {
		 	if( (sub_ind==7 && type_rki==0) || (sub_ind==9 && type_rki==1) ){
		 		tree_down(0,0); 
				ret(0);
			}	     
	     }
	else if(but==butD_)
		{
		if(type_rki==0) sub_ind=7;
		else if(type_rki==1) sub_ind=9;
		}
	}
else if(ind==iRKI) // индикация данных с РКИ
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		if(type_rki==0) gran_char(&sub_ind,0,12);
		else {
			if(count_Iddt==0) gran_char(&sub_ind,0,39);
			else gran_char(&sub_ind,0,39+(count_Iddt<<1) );
		}
		}
	else if(but==butU)
		{
		sub_ind--;
		if(type_rki==0) gran_char(&sub_ind,0,12);
		else {
			if(count_Iddt==0) gran_char(&sub_ind,0,39);
			else gran_char(&sub_ind,0,39+(count_Iddt<<1) );
		}
		}
	else if(but==butL || but==butE)
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	else if(but==butD_)
		{
		if(type_rki==0) sub_ind=12;
		else {
			if(count_Iddt==0) sub_ind=39;
			else sub_ind=39+(count_Iddt<<1);
		}
		}
	else if(but==butU_)	sub_ind=0;	     
     }
//o_12_s
else if(ind==iLVBD) // индикация данных с LVBD
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,1+lvbd_num_alarm_status);
		}
	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,1+lvbd_num_alarm_status);
		}
	else if(but==butL || but==butE)
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	else if(but==butD_)
		{
		sub_ind=1+lvbd_num_alarm_status;
		}
	else if(but==butU_)	sub_ind=0;	     
     }
//---------
else if(ind==iSetLVBD){	
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		if(sub_ind==5) {index_set=4;}
		if(sub_ind==6) sub_ind=7;
		gran_char(&sub_ind,0,9);
		}
	else if(but==butU)
		{
		sub_ind--;
		if(sub_ind==6) sub_ind=5;
		gran_char(&sub_ind,0,9);
		}
	else if(but==butL){
		if(sub_ind==0) command_lvbd=1;			//порог включения Uипс
		else if(sub_ind==1) command_lvbd=37;		//порог включения Uакб
		else if(sub_ind==2) command_lvbd=5;   	//порог отключения 1
		else if(sub_ind==3) command_lvbd=9;   	//порог отключения 2
		else if(sub_ind==4) command_lvbd=13;   	//Задержка
		else if(sub_ind==5) command_lvbd=17;   	//Режим реле
		else if(sub_ind==7) command_lvbd=21;   	//Адрес
		else if(sub_ind==8) command_lvbd=25;   	//Скорость
		lvbd_zapros=2;//o_15
	}
	else if(but==butL_){
		if(sub_ind==0) command_lvbd=2;
		else if(sub_ind==1) command_lvbd=38;
		else if(sub_ind==2) command_lvbd=6;
		else if(sub_ind==3) command_lvbd=10;
		else if(sub_ind==4) command_lvbd=14;
		else if(sub_ind==5) command_lvbd=18;
		else if(sub_ind==7) command_lvbd=22;
		else if(sub_ind==8) command_lvbd=26;
		lvbd_zapros=2;//o_15
	}
	else if(but==butR){
		if(sub_ind==0) command_lvbd=3;
		else if(sub_ind==1) command_lvbd=39;
		else if(sub_ind==2) command_lvbd=7;
		else if(sub_ind==3) command_lvbd=11;
		else if(sub_ind==4) command_lvbd=15;
		else if(sub_ind==5) command_lvbd=19;
		else if(sub_ind==7) command_lvbd=23;
		else if(sub_ind==8) command_lvbd=27;
		lvbd_zapros=2;//o_15
	}
	else if(but==butR_){
		if(sub_ind==0) command_lvbd=4;
		else if(sub_ind==1) command_lvbd=40;
		else if(sub_ind==2) command_lvbd=8;
		else if(sub_ind==3) command_lvbd=12;
		else if(sub_ind==4) command_lvbd=16;
		else if(sub_ind==5) command_lvbd=20;
		else if(sub_ind==7) command_lvbd=24;
		else if(sub_ind==8) command_lvbd=28;
		lvbd_zapros=2;//o_15
	}
	else if(but==butE)
	     {
		 	if( sub_ind==9 ){
		 		tree_down(0,0); 
				ret(0);
			}	     
	     }
	else if(but==butD_)
		{
		sub_ind=9;
		}
	

}
//----------
else if(ind==iK_LVBD){
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,2);
		}
	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,2);
		}
   	else if(but==butL){
		if(sub_ind==0) command_lvbd=29;			//Uips
		else if(sub_ind==1) command_lvbd=33;   	//Ubat
		lvbd_zapros=2;//o_15
	}
	else if(but==butL_){
		if(sub_ind==0) command_lvbd=30;
		else if(sub_ind==1) command_lvbd=34;
		lvbd_zapros=2;//o_15
	}
	else if(but==butR){
		if(sub_ind==0) command_lvbd=31;
		else if(sub_ind==1) command_lvbd=35;
		lvbd_zapros=2;//o_15
	}
	else if(but==butR_){
		if(sub_ind==0) command_lvbd=32;
		else if(sub_ind==1) command_lvbd=36;
		lvbd_zapros=2;//o_15
	}
	else if(but==butE)
	     {
		 	if( sub_ind==2 ){
		 		tree_down(0,0); 
				ret(0);
			}	     
	     }
	else if(but==butD_)
		{
		sub_ind=2;
		}

}
else if(ind==iSetENMV)
	{
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		gran_char(&sub_ind,0,NUMENMV);
		}
	else if(but==butU)
		{
		sub_ind--;
		gran_char(&sub_ind,0,NUMENMV);
		}
   	else if(but==butL)
		{
		if(sub_ind<NUMENMV) 
			{
			--enmv_modbus_adress[sub_ind];
			lc640_write_int(EE_ENMV_MODBUS_ADRESS_1+(sub_ind*2),enmv_modbus_adress[sub_ind]);
			}		
		}
	else if(but==butL_)
		{
		if(sub_ind<NUMENMV) 
			{
			enmv_modbus_adress[sub_ind]-=10;
			lc640_write_int(EE_ENMV_MODBUS_ADRESS_1+(sub_ind*2),enmv_modbus_adress[sub_ind]);
			}
		}
	else if(but==butR)	
		{
		if(sub_ind<NUMENMV) 
			{
			++enmv_modbus_adress[sub_ind];
			lc640_write_int(EE_ENMV_MODBUS_ADRESS_1+(sub_ind*2),enmv_modbus_adress[sub_ind]);
			}
		}
	else if(but==butR_)
		{
		if(sub_ind<NUMENMV) 
			{
			enmv_modbus_adress[sub_ind]+=10;
			lc640_write_int(EE_ENMV_MODBUS_ADRESS_1+(sub_ind*2),enmv_modbus_adress[sub_ind]);
			}
		}
	else if(but==butE)
	     {
		if(sub_ind<NUMENMV) 
			{
			enmv_modbus_adress[sub_ind]+=50;
			lc640_write_int(EE_ENMV_MODBUS_ADRESS_1+(sub_ind*2),enmv_modbus_adress[sub_ind]);
			}	
		else {tree_down(0,0); ret(0);} 			     
		}
	else if(but==butD_)
		{
		sub_ind=NUMENMV;
		}
	}	
//o_12_e
	// сетевые вводы
else if(ind==iNET_IN)
	{ // подменю сетевые вводы
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		if(sub_ind==11) sub_ind=13;
		gran_char(&sub_ind,0,23);
		}
	else if(but==butU)
		{
		sub_ind--;
		if(sub_ind==12) sub_ind=10;
		gran_char(&sub_ind,0,23);
		}
	else if(but==butL || but==butE)
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	else if(but==butD_)
		{
		sub_ind=23;
		}
	else if(but==butU_)	sub_ind=0;	
	}
else if(ind==iK_Net_In)
	{ // подменю сетевые вводы
	ret(1000);
	if(but==butD)
		{
		sub_ind++;
		if(sub_ind==6) index_set=6;
		
		gran_char(&sub_ind,0,12);
		}
	else if(but==butU)
		{
		sub_ind--;
		if(sub_ind==5) index_set=3;
		gran_char(&sub_ind,0,12);
		}
	else if( but==butE)
	     {
	     tree_down(0,0);
	     ret(0);
	     }
	else if(but==butD_)
		{
		sub_ind=12;
		}
	else if(but==butU_)	sub_ind=0;	
	else if(but==butR) { if(sub_ind<12) command_net_in=15+sub_ind*4; net_in_zapros=2;} //o_15 
	else if(but==butR_) { if(sub_ind<12) command_net_in=16+sub_ind*4;  net_in_zapros=2;} //o_15 
	else if(but==butL) { if(sub_ind<12) command_net_in=17+sub_ind*4;  net_in_zapros=2;} //o_15 
	else if(but==butL_) { if(sub_ind<12) command_net_in=18+sub_ind*4;  net_in_zapros=2;} //o_15 

	}
}

//***********************************************
//***********************************************
//***********************************************
//***********************************************
//***********************************************
void SysTick_Handler (void) 	 /* SysTick Interrupt Handler (1ms)    */
{
//sys_plazma++;
b2000Hz=1;

if(bTPS)
	{
///	LPC_GPIO1->FIODIR|=(1UL<<26);
///	LPC_GPIO1->FIOPIN^=(1UL<<26);
	}

if(++t0cnt4>=2)
	{
	t0cnt4=0;
	b1000Hz=1;
	
	delay_decrement();
	modbus_timeout_decrement();
	
	///	if(ce102m_delayCnt)ce102m_delayCnt--;	

	///	bFF=(char)(GET_REG(LPC_GPIO0->FIOPIN, 27, 1));
	///	if(bFF!=bFF_) hz_out++;
	///	bFF_=bFF;


	if(++t0cnt5>=20)
		{
		t0cnt5=0;
		b50Hz=1;
		}
		
	if(++t0cnt>=10)
		{
		t0cnt=0;
		b100Hz=1;

		hz_out_cnt++;
		if(hz_out_cnt>=500)
			{	
			hz_out_cnt=0;
			net_F=hz_out;
			hz_out=0;
			}

		if(++t0cnt0>=10)
			{
			t0cnt0=0;
			b10Hz=1;
			beep_drv();
			if(main_10Hz_cnt<10000) main_10Hz_cnt++;
			}

		if(t0cnt0==5)
			{
			//beep_drv();
			}

		if(++t0cnt1>=20)
			{
			t0cnt1=0;
			b5Hz=1;
			if(bFL5)bFL5=0;
			else bFL5=1;     
			}

		if(++t0cnt2>=50)
			{
			t0cnt2=0;
			b2Hz=1;
			if(bFL2)bFL2=0;
			else bFL2=1;

			}         

		if(++t0cnt3>=100)
			{
			t0cnt3=0;
			b1Hz=1;
			if(main_1Hz_cnt<10000) main_1Hz_cnt++;
			if(bFL)bFL=0;
			else bFL=1;

			t0cntMin++;
			if(t0cntMin>=60)
				{
				t0cntMin=0;
				b1min=1;
				}
			}
		}

	}


///if(modbus_timeout_cnt<6)
///	{
///	modbus_timeout_cnt++;
///	if(modbus_timeout_cnt>=6)
///		{
///		bMODBUS_TIMEOUT=1;
///		}
///	}
///else if (modbus_timeout_cnt>6)
///	{
///	modbus_timeout_cnt=0;
///	bMODBUS_TIMEOUT=0;
///	}


/*
if(modbus2_timeout_cnt<6)
	{
	modbus2_timeout_cnt++;
	if(modbus2_timeout_cnt>=6)
		{
		bMODBUS2_TIMEOUT=1;
	//	plazmaSS_fso[1]++;
		}
	}
else if (modbus2_timeout_cnt>6)
	{
	modbus2_timeout_cnt=0;
	bMODBUS2_TIMEOUT=0;
	}
*/

//LPC_GPIO0->FIOCLR|=0x00000001;
return;          



//LPC_GPIO0->FIOCLR|=0x00000001;
}

//===============================================
//===============================================
//===============================================
//===============================================
int main(void)
{/*

rcu_periph_clock_enable(RCU_GPIOB);
gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_14);
gpio_bit_reset(GPIOB,GPIO_PIN_14);
while(1){};*/
char plazma, plazma_;
  
	
    //gd_eval_led_init(LED2);
	
	rcu_periph_clock_enable(RCU_GPIOD);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOA);
	
	
    /* configure led GPIO port */ 
  gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_14);
	gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);
	gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_7);	
	//gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
	
    GPIO_BC(GPIOC) = GPIO_PIN_13;
	//GPIO_BOP(GPIOC) = GPIO_PIN_13;
	GPIO_BOP(GPIOB) = GPIO_PIN_14;
	GPIO_BOP(GPIOA) = GPIO_PIN_12;
	//
    //gd_eval_led_init(LED3);
    //gd_eval_led_init(LED4);

systick_config();
	//GPIO_BC(GPIOC) = GPIO_PIN_13;
	//GPIO_BOP(GPIOC) = GPIO_PIN_13;
	//GPIO_BC(GPIOC) = GPIO_PIN_13;
    //while(1){};
//выключаем AD7705
//gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
//gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
//gpio_bit_reset(GPIOD, GPIO_PIN_5);
//gpio_bit_set(GPIOD, GPIO_PIN_6);

  
    /* enable GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOA);

    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART0);

    /* connect port to USARTx_Tx */
    gpio_init(GPIOA, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);

    /* connect port to USARTx_Rx */
    gpio_init(GPIOA, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_10);

    /* USART configure */
    usart_deinit(USART0);
    usart_baudrate_set(USART0, 9600U);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_enable(USART0);

#ifndef LCD_OFF    
lcd_init(); //strobe(); 
lcd_on();
lcd_clear();
#endif



		

	//strobe();
ind=iMn_220_IPS_TERMOKOMPENSAT;	
//lc640_write(100,79);

ad7705_reset();
delay_1ms(20);

ad7705_write(0x21);
ad7705_write(0x0d); 
ad7705_write(0x11);
ad7705_write(0x44);

intern_bus_can_init();
//can0_init();

///printf("\r\n\n Power On Reset occurred....");

if (bkp_data_read(BKP_DATA_0) != 0xA5A5)
	{
        /* backup data register value is not correct or not yet programmed
        (when the first time the program is executed) */
        //printf("\r\n This is a RTC demo!\r\n");
        //printf("\r\n\n RTC not yet configured....");

	/* RTC configuration */
	rtc_configuration();

        //printf("\r\n RTC configured....");

        /* adjust time by values entred by the user on the hyperterminal */
        //time_adjust();

	bkp_data_write(BKP_DATA_0, 0xA5A5);
	}
else
	{

	pmu_backup_write_enable();
	bkp_data_write(BKP_DATA_0, 0xA5A6);
	bkp_data_write(BKP_DATA_1, 0x1);
        /* check if the power on reset flag is set */
        //if (rcu_flag_get(RCU_FLAG_PORRST) != RESET){
            //printf("\r\n\n Power On Reset occurred....");
        //}else if (rcu_flag_get(RCU_FLAG_SWRST) != RESET){
           // /* check if the pin reset flag is set */
            //printf("\r\n\n External Reset occurred....");
        //}
        //printf("\r\n No need to configure RTC....");
        /* wait for RTC registers synchronization */
	rtc_register_sync_wait();

        /* enable the RTC second */
	rtc_interrupt_enable(RTC_INT_SECOND);

        /* wait until last write operation on RTC registers has finished */
	rtc_lwoff_wait();
	}
memo_read();
	
calendar_hndl();
time_hndl();

adc_init();
modbus_init(MODBUS_BAUDRATE*10UL);

//tree_up(iMn_220_IPS_TERMOKOMPENSAT,0,0,0);

	
/*	
    while(1){
		int i;
	
		for(i =0; i<500U; i++) GPIO_BOP(GPIOD) = GPIO_PIN_7;
		delay_1ms(200);
		for(i =0; i<500U; i++) GPIO_BC(GPIOD) = GPIO_PIN_7;
		delay_1ms(400);
		}*/

//init_TcpNet ();



while (1)
	{
	intern_bus_can_in_an();
	if(bMODBUS_EOF)
		{
		bMODBUS_EOF=0;
		//modbus_plazma++;;
		modbus_in();
///		modbus_puts(); //o_16
		}		
	if(b2000Hz)
		{
		b2000Hz=0;		

		plazma_=!plazma_;
		if(plazma_)
			{
			GPIO_BOP(GPIOB) = GPIO_PIN_14;
			GPIO_BOP(GPIOA) = GPIO_PIN_12;
			}
		else 
			{
			GPIO_BC(GPIOB) = GPIO_PIN_14;
			GPIO_BC(GPIOA) = GPIO_PIN_12;
			}
		}	

	if(b1000Hz)
		{
		b1000Hz=0;		

		}
		
	if(b50Hz)
		{
		b50Hz=0;
		
		intern_bus_can_hndl();
		}
		
	if(b100Hz)
		{
		b100Hz=0;		
			
		if((!bRESET_INT_WDT)&&(!bRESET_EXT_WDT))but_drv();
		
		but_an();

		adc_hndl();			
		}		
		
	if(b10Hz)
		{
		b10Hz=0;		

		ind_hndl(); 
		bitmap_hndl();
		lcd_out(lcd_bitmap);
		}
		
	if(b5Hz)
		{
		b5Hz=0;

		if(!bRESET_EXT_WDT)
			{
			ad7705_drv();
			}
		if(!bRESET_EXT_WDT)
			{
			memo_read();
			}		

			
		
			
		}		
		
	if(b2Hz)
		{
		b2Hz=0;		

		calendar_hndl();
		time_hndl();
		//ad7705_drv();
		}
		
	if(b1Hz)
		{
		b1Hz=0;	

		plazma_25++;			
			
		plazma=!plazma;
		if(plazma)
			{
			GPIO_BOP(GPIOD) = GPIO_PIN_7;
			}
		else 
			{
			GPIO_BC(GPIOD) = GPIO_PIN_7;
			}
			
		}
		
	}

	
while (1)
//	{}
	{
///	bTPS=0; 
     //timer_poll ();
 ///    main_TcpNet ();

	//watchdog_reset();

//	if(bCAN0_IN)
		//{
		//bCAN0_IN=0;
		//can0_in_an();
		//}
	intern_bus_can_in_an();
		
	if(bMODBUS_EOF)
		{
		bMODBUS_EOF=0;
		//modbus_plazma++;;
/////		modbus_in();
///		modbus_puts(); //o_16
		}

/*	if(bMODBUS2_TIMEOUT)
		{
		bMODBUS2_TIMEOUT=0;
		//modbus_plazma++;;
		modbus2_in();
		}*/

///	if(bRXIN1) 
///		{
///		bRXIN1=0;
	
///		uart_in1();
///		}

///	if(bRXIN0) 
///		{
///		bRXIN0=0;
	
///		uart_in0();
///		} 

/*	if(bRXIN_SC16IS700) 
		{
		bRXIN_SC16IS700=0;
	
		uart_in_SC16IS700();
		}*/

	/*
	if(bRXIN1) 
		{
		bRXIN1=0;
	
		uart_in1();
		}*/ 
     if(b10000Hz)
		{
		b10000Hz=0; 
		

		}

     if(b2000Hz)
		{
		b2000Hz=0;
		///if(adc_window_cnt<200)adc_window_cnt++;

		 
		///adc_drv7();
		
		}

	if(b1000Hz)
		{
		b1000Hz=0;
		//#ifdef MCP2515_CAN
		
		//mcp2515_read_status();
		//#endif

		#ifdef SC16IS740_UART
		//sc16is700_uart_hndl();
		sc16is700_uart_hndl_1(); //o_16
		#endif		
		}
	
	if(b100Hz)
		{
		b100Hz=0;

		//LPC_GPIO2->FIODIR|=(1<<7);
		//LPC_GPIO2->FIOPIN^=(1<<7);		

		

		
	/////	adc_hndl();
		}
		 
	if(b50Hz)
		{
		b50Hz=0;
		

 		///#if defined UKU_6U || defined UKU_220_IPS_TERMOKOMPENSAT  || defined UKU_220_V2
		///enmv_trap();
		///#endif
		}

	///if(bMODBUS_TIMEOUT)
		///{
		///bMODBUS_TIMEOUT=0;
		//modbus_plazma++;;
		//modbus_in();
		///modbus_puts(); //o_16
		///}	
	
	if(b10Hz)
		{
		///char i;
		b10Hz=0;
		
		//strobediv10();
		//plazma_25=lc640_read(100);
		//strobediv10();
     ///timer_tick ();
     ///tick = __TRUE;

		//...rele_hndl();
		//rele_drv();
				
		///u_necc_hndl();
		
		///for(i=0;i<NUMIST;i++)bps_drv(i);
		///bps_hndl();

		//inv_search();
		
		//if(NUMINV) {for(i=0;i<NUMINV;i++)inv_drv(i);}		  
		
		//nv[0]._Uii=123;


		///if(BAT_IS_ON[0]==bisON)bat_drv(0);
		///if(BAT_IS_ON[1]==bisON)bat_drv(1);
		///bat_hndl();

#ifdef UKU_220_IPS_TERMOKOMPENSAT_
		if(NUMBAT)
			{
			bat_drv(0);		
			if(main_10Hz_cnt>200)
				{
				if(abs(Ib_ips_termokompensat[0])>IKB) 
					{
					if((bat_ips[0]._av&1))avar_bat_ips_hndl(0);
					}
				}
			}
		if(NUMBAT>1)
			{
			bat_drv(1);		
			if(main_10Hz_cnt>200)
				{
				if(abs(Ib_ips_termokompensat[1])>IKB) 
					{
					if((bat_ips[1]._av&1))avar_bat_ips_hndl2(0);
					}
				}
			}
#ifdef APSENERGIA
		{
		if(Ib_ips_termokompensat<-150)
			{
			if(apsEnergiaCnt<30)apsEnergiaCnt++;
			else apsEnergiaCnt=30; 
			}
		else if(Ib_ips_termokompensat>-150)
			{
			if(apsEnergiaCnt>0)apsEnergiaCnt--;
			else apsEnergiaCnt=0;
			}
		if (apsEnergiaCnt<1)apsEnergiaStat=0; 		//батарея заряжается
		else if (apsEnergiaCnt>29)apsEnergiaStat=1; //батарея разряжается
		 
		//if(num_of_wrks_bps)apsEnergiaStat=0;
		//else if (!num_of_wrks_bps)apsEnergiaStat=1;
		}
#endif
		ipsBlckHndl(0);
#endif				
		///unet_drv();

		
		
/////		ind_hndl(); 
		///#ifndef SIMULATOR
/////		bitmap_hndl();
		///if(!bRESET_EXT_WDT)
		///	{
#ifndef LCD_OFF
			//lcd_out(lcd_bitmap);
#endif
		///	}
		///#endif
		//ad7705_drv();
		//ad7705_write(0x20);

		///adc_window_cnt=0;  

		  
		

#ifdef 	UKU_FSO
		cntrl_hndl_FSO();
#elif defined	UKU_TELECORE2017
		cntrl_hndl_telecore2017();
		lakb_hndl();
#elif defined	TELECORE
		cntrl_hndl_telecore();
		lakb_hndl();
#else 
		///cntrl_hndl();
#endif				  


/////		ext_drv();
		///avt_hndl();
/////		ret_hndl();

/*		if(++sc16is700_spi_init_cnt>=13)
			{
			sc16is700_spi_init_cnt=0;
			sc16is700_init((uint32_t)(MODBUS_BAUDRATE*10UL));
			}*/
		///energometr_hndl();
/////		mess_hndl();	   
		}

	if(b5Hz)
		{
		b5Hz=0;		

		plazma=!plazma;
		if(plazma)
			{
			GPIO_BOP(GPIOB) = GPIO_PIN_14;
			GPIO_BOP(GPIOA) = GPIO_PIN_12;
			GPIO_BOP(GPIOD) = GPIO_PIN_7;
			}
		else 
			{
			GPIO_BC(GPIOB) = GPIO_PIN_14;
			GPIO_BC(GPIOA) = GPIO_PIN_12;
			GPIO_BOP(GPIOD) = GPIO_PIN_7;
			}

		//usart_data_transmit(USART0, 0x55);
		//printf("adc_buff_[5] = %05d; adc_buff_[6] = %05d adc_buff_[1] = %05d; adc_buff_[2] = %05d\r\n", adc_buff_[5], adc_buff_[6], adc_buff_[1], adc_buff_[2]);
		//printf("reg_func4[0] = %08X( %02x ) reg_func4[1] = %08X( %02x ) reg_func4[2] = %08X( %02x ) reg_func4[0] = %08X( %02x )\r\n", (int)reg_func4[0], (char)(*(reg_func4[0])), (int)reg_func4[1],(char)(*(reg_func4[1])), (int)reg_func4[2], (char)(*(reg_func4[2])), (int)reg_func4[3], (char)(*(reg_func4[3])));
		//printf("&reg_func4[0] = %08X &reg_func4[1] = %08X &reg_func4[2] = %08X &reg_func4[3] = %08X\r\n", (int)&reg_func4[0], (int)&reg_func4[1],(int)&reg_func4[2], (int)&reg_func4[3]);
		//printf("*(0x20002184) = %08X\r\n", (int)(*((unsigned char*)0x20002184)));
		//printf("reg_func4[0] = %08X   &reg_func4[0] = %08X   *(0x20002184) = %08X   *(0x20002188) = %08X   *(0x200040CF) = %02X   *(0x200040CE) = %02X\r\n", (int)reg_func4[0], (int)&reg_func4[0], (int)(*((unsigned char**)0x20002184)), (int)(*((unsigned char**)0x20002188)), (char)(*((unsigned char*)0x200040cf)), (char)(*((unsigned char*)0x200040ce)));
		//printf("reg_func4[2] = %08X   &reg_func4[2] = %08X   *(0x2000218c) = %08X   *(0x20002190) = %08X   *(0x200040d1) = %02X   *(0x200040d0) = %02X\r\n", (int)reg_func4[2], (int)&reg_func4[2], (int)(*((unsigned char**)0x2000218c)), (int)(*((unsigned char**)0x20002190)), (char)(*((unsigned char*)0x200040d1)), (char)(*((unsigned char*)0x200040d0)));

//		lcd_init();  
		//lcd_on();
		//lcd_clear();
		
		  
///		if(!bRESET_EXT_WDT)
///			{
///			ad7705_drv();
///			}
///		if(!bRESET_EXT_WDT)
///			{
/////			memo_read();
///			}
///		LPC_GPIO1->FIODIR|=(1UL<<26);
/////		matemat();
		
///		
///		if(!bRESET_EXT_WDT)avar_hndl();
///		zar_superviser_drv();
///		snmp_data();
		//LPC_GPIO1->FIODIR|=(1UL<<31);
		//LPC_GPIO1->FIOPIN^=(1UL<<31);

		//#ifdef UKU_FSO
		//plazma_fso++;
		//putchar_sc16is700(0x55);
		//#endif 
		//can_bps_out(0,0,0xed,4,5,6,7,8);
  		}
		 
	if(b2Hz)
		{
		b2Hz=0;


///		http_data();
		
				//uart_out_adr1(dig,150);
		//sc16is700_wr_buff(CS16IS7xx_THR, 20);

		//sc16is700_wr_byte(CS16IS7xx_LCR, 0x80);
		//can1_out(cnt_net_drv,cnt_net_drv,GETTM,bps[cnt_net_drv]._flags_tu,*((char*)(&bps[cnt_net_drv]._vol_u)),*((char*)((&bps[cnt_net_drv]._vol_u))+1),*((char*)(&bps[cnt_net_drv]._vol_i)),*((char*)((&bps[cnt_net_drv]._vol_i))+1));
  		
		//usart_data_transmit(UART6, 0x55);
		
		}
///	if(bMODBUS_TIMEOUT)
///		{
///		bMODBUS_TIMEOUT=0;
		//modbus_plazma++;;
		//modbus_in();
///		modbus_puts(); //o_16
///		}

	if(b1Hz)
		{
		b1Hz=0;
		//modbus_big_buffer[0]++;
		//modbus_big_buffer[1]--;
		plazma_SS++;
		//can_rx_plazma++;
///		bat_flag();	 
	    #if defined UKU_6U || defined UKU_220_IPS_TERMOKOMPENSAT  || defined UKU_220_V2 
/////		rki_zapros=1;//o_14 
/////		if(NUMLVBD) lvbd_zapros=1; //o_15
/////		if(num_net_in) net_in_zapros=1;	 //o_15
/////		if(NUMBDR) bdr_zapros=1; //o_15 
/////	    if(NUMENMV>0 && NUMENMV<9 && enmv_puts_en==0)  { //o_13 
/////			if(delay_enmv_puts>10) modbus_zapros_DI();
/////			else ++delay_enmv_puts;	// задержка при включении
/////		}
		#endif
		//printf("modbus_big_buffer[0] = %08X   modbus_big_buffer[1] = %08X   modbus_big_buffer[2] = %08X   \r\n", (int)modbus_big_buffer[0], (int)modbus_big_buffer[1], (int)modbus_big_buffer[2]);

		//printf("reg_func4[0] = %08X   &reg_func4[0] = %08X   *(0x20002184) = %08X   *(0x20002188) = %08X   *(0x200040CF) = %02X   *(0x200040CE) = %02X\r\n", (int)reg_func4[0], (int)&reg_func4[0], (int)(*((unsigned char**)0x20002184)), (int)(*((unsigned char**)0x20002188)), (char)(*((unsigned char*)0x200040cf)), (char)(*((unsigned char*)0x200040ce)));
		
		//lc640_write(100,plazma_25+3);
		
//modbus_transmit_frame(modbus_plazma_buff,10);
///		bps_I_phantom++;

///		if(bps_I_phantom>=100)bps_I_phantom=0;

///		if(!bRESET_INT_WDT)
///			{
///			watchdog_reset();
///			}
		//can1_out_adr((char*)&net_U,21);
		
///		samokalibr_hndl();
///		num_necc_hndl();
		//zar_drv();
///		ubat_old_drv();
///		kb_hndl();
/////		beep_hndl();
///		avg_hndl();
///		vz_drv();	 
///		avz_drv();
///		ke_drv();
///		mnemo_hndl();
		#ifndef UKU_FSO
///		vent_hndl();
		#endif //UKU_FSO
		#ifdef UKU_FSO
		vent_hndl_fso();
		#endif //UKU_FSO
///		plazma_plazma_plazma++;	   
		
///		if(++ind_reset_cnt>=60)
///			{
///			ind_reset_cnt=0;
///			lcd_init();
///			lcd_on();
///			lcd_clear();
///			}
       	#ifndef UKU_FSO        
 ///       vent_hndl();
		#endif //UKU_FSO
		#ifdef 	UKU_TELECORE2017
		klimat_hndl_telecore2017();
		#elif	TELECORE
		klimat_hndl_telecore2015();
		#else 
		//cntrl_hndl();
		#endif	
		  
///		if(t_ext_can_nd<10) t_ext_can_nd++;
		
		//if(main_1Hz_cnt<200)main_1Hz_cnt++;









		#ifdef UKU_220_IPS_TERMOKOMPENSAT

///		speedChargeHndl();
///		averageChargeHndl();
///		vz1_drv();
///		vz2_drv();
		#endif

///		can_reset_hndl();
///		npn_hndl();
///		loadoff_hndl();
/*		#ifdef UKU_220_IPS_TERMOKOMPENSAT
		if((AUSW_MAIN==22063)||(AUSW_MAIN==22023)||(AUSW_MAIN==22043))rs232_data_out_tki();
		else if(AUSW_MAIN==22010)rs232_data_out_1();
		else rs232_data_out();
		#endif */	
 
		//modbus_registers_transmit(MODBUS_ADRESS,4,0,5);
		
	/*	putchar2(0x56);
		putchar2(0x57);
		putchar2(0x58);
		putchar2(0x59);
		putchar2(0x5a);*/

///		powerAntiAliasingHndl();

		#ifdef UKU_220_IPS_TERMOKOMPENSAT
/////		outVoltContrHndl();
/////		vent_resurs_hndl();
		

/////		ips_current_average_hndl();	  	//процедура выравнивания токов между комплектами ЗВУ
		#endif

		//SET_REG(LPC_GPIO2->FIODIR,1,2,1);
		//SET_REG(LPC_GPIO2->FIOPIN,1,2,1);
		//putchar1(0x56);
		//LPC_PINCON->PINSEL4 &= ~0x0000003f;
	//	LPC_PINCON->PINSEL4 |= 0x0000000A;	/* Enable RxD1 P2.1, TxD1 P2.0 */
		//LPC_GPIO2->FIODIR|=(4UL<<0);
		//LPC_GPIO2->FIOPIN|=(4UL<<0);
		//putchar1(0x78);
		
///		time_sinc_hndl();

///		if(uart1_net_cnt<10) uart1_net_cnt++;
///		u_avt_set_hndl();
		#ifdef UKU_ZVU
///		bat_hndl_zvu(0);
///		bat_hndl_zvu(1);
///		amper_chas_cnt_drv(0);
///		amper_chas_cnt_drv(1);
		#endif
///		apv_drv();

///		bat_net_src_hndl();				//Программа определения источника энергии (батарея или сеть)

		}

	if(b1min)
		{
		b1min=0;

		///if((tloaddisable_cmnd)&&(tloaddisable_cmnd<=10))
		///	{
		///	tloaddisable_cmnd--;
		///	if(!tloaddisable_cmnd)tloaddisable_cmnd=20;
		///	}
		///if((tbatdisable_cmnd)&&(tbatdisable_cmnd<=10))
		///	{
		///	if(!tbatdisable_cmnd)tbatdisable_cmnd=20;
		///	}
		///
		///numOfForvardBps_hndl();			//Программа смены первого источника для равномерного износа БПСов
		///}

	///}
///		if((tloaddisable_cmnd)&&(tloaddisable_cmnd<=10))
			///{
			///tloaddisable_cmnd--;
			///if(!tloaddisable_cmnd)tloaddisable_cmnd=20;
			///}
		///if((tbatdisable_cmnd)&&(tbatdisable_cmnd<=10))
			///{
			///if(!tbatdisable_cmnd)tbatdisable_cmnd=20;
			///}
		
		///numOfForvardBps_hndl();			//Программа смены первого источника для равномерного износа БПСов
		///}

		}
	}
}

