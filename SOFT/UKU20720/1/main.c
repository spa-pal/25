

//#define HXTAL_VALUE	10000000U

#include <stdio.h>
#include "gd32f20x.h"
//#include "gd32f207c_eval.h"
#include "systick.h"
#include "mcu_depend_things.h"
#include "main.h"
#include "simbol.h"
#include "common_func.h"
#include "AGM1232_uku20720.h"
#include "25lc640.h"
#include "ad7705.h"
#include "rtc.h"
#include "ret.h"
#include "gran.h"
#include "can0.h"
#include "cmd.h"
#include "mess.h"
#include "control.h"
#include "plug.h"
#include "curr_version.h"
#include "modbus.h"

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

//***********************************************
//Состояние батарей
BAT_STAT bat[2],bat_ips[2];
signed short		bat_u_old_cnt;
signed short 		Ib_ips_termokompensat[2];
signed short		Ib_ips_termokompensat_temp[2];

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
//Отладка
short plazma_SS;
short plazma_ad7705;
short plazma_25;
short can_rx_plazma;
short adc_plazma[10];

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
		int2lcdyx(modbus_tx_counter,1,4,0);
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
		int2lcdyx(*(reg_func4[690]),0,11,0);
		int2lcdyx(*(reg_func4[691]),0,16,0);

		int2lcdyx(modbus_big_buffer[717],1,5,0);
		int2lcdyx(*(reg_func4[1434]),1,11,0);
		int2lcdyx(*(reg_func4[1435]),1,16,0);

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
	int2lcdyx(plazma_ad7705,0,4,0);
	int2lcdyx(plazma_25,0,14,0);
	
	int2lcdyx(ad7705_buff_[0],1,6,0);
	int2lcdyx(ad7705_buff_[1],2,6,0);
	
	//int2lcdyx(rtc_counter_get(),2,6,0);
	//int2lcdyx(bkp_data_read(BKP_DATA_1),2,13,0);
	//int2lcdyx(bkp_data_read(BKP_DATA_0),2,19,0);
	int2lcdyx(can_rx_plazma,2,19,0);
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

	int2lcdyx(rtc_counter_get(),3,19,0);		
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
	     	modbus_transmit_big_frame(5,4,&reg_func4[0],10);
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
	if(but==butR_)
		{
	     tree_up(iSet_T,0,0,0);
		ret(1000);
		phase=0;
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
			///beep_drv();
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
{  
	char plazma;
    //gd_eval_led_init(LED2);
	
	rcu_periph_clock_enable(RCU_GPIOD);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOA);
	
	
    /* configure led GPIO port */ 
    gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_14);
	gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);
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


can0_init();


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

calendar_hndl();
time_hndl();

adc_init();
modbus_init(115200);

tree_up(iDeb,3,0,0);

{
short i;
for(i=0;i<1000;i++)
	{
	modbus_big_buffer[i]=i;
	}

modbus_big_buffer[0]=0x1234;
modbus_big_buffer[1]=0x5678;
modbus_big_buffer[2]=0x9abc;	
	
for(i=0;i<1000;i++)
	{
	reg_func4[i*2]=(unsigned char*)&modbus_big_buffer[i]+1;
	reg_func4[i*2+1]=(unsigned char*)&modbus_big_buffer[i];
	}
	
}
	
while (1)
//	{}
	{
///	bTPS=0; 
     //timer_poll ();
 ///    main_TcpNet ();

	//watchdog_reset();

	if(bCAN0_IN)
		{
		bCAN0_IN=0;
		can0_in_an();
		}

///	if(bMODBUS_TIMEOUT)
///		{
///		bMODBUS_TIMEOUT=0;
		//modbus_plazma++;;
		//modbus_in();
///		modbus_puts(); //o_16
///		}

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
		#ifdef MCP2515_CAN
		can_mcp2515_hndl();
		//mcp2515_read_status();
		#endif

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

		
		if((!bRESET_INT_WDT)&&(!bRESET_EXT_WDT))but_drv();
		
		but_an();
		
		adc_hndl();
		}
		 
	if(b50Hz)
		{
		b50Hz=0;
		
		///net_drv();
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

		
				
		///u_necc_hndl();
		
		///for(i=0;i<NUMIST;i++)bps_drv(i);
		///bps_hndl();

		//inv_search();
		
		//if(NUMINV) {for(i=0;i<NUMINV;i++)inv_drv(i);}		  
		
		//nv[0]._Uii=123;


		///if(BAT_IS_ON[0]==bisON)bat_drv(0);
		///if(BAT_IS_ON[1]==bisON)bat_drv(1);
		///bat_hndl();

#ifdef UKU_220_IPS_TERMOKOMPENSAT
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
		ipsBlckHndl();
#endif				
		///unet_drv();

		
		
		ind_hndl(); 
		///#ifndef SIMULATOR
		bitmap_hndl();
		///if(!bRESET_EXT_WDT)
		///	{
#ifndef LCD_OFF
			lcd_out(lcd_bitmap);
#endif
		///	}
		///#endif
		//ad7705_drv();
		//ad7705_write(0x20);

		///adc_window_cnt=0;  

		  
		///mess_hndl();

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

		//ret_hndl();
		///ext_drv();
		///avt_hndl();
		///ret_hndl();

/*		if(++sc16is700_spi_init_cnt>=13)
			{
			sc16is700_spi_init_cnt=0;
			sc16is700_init((uint32_t)(MODBUS_BAUDRATE*10UL));
			}*/
		///energometr_hndl();	   
		}

	if(b5Hz)
		{
		b5Hz=0;		

		plazma=!plazma;
		if(plazma)GPIO_BOP(GPIOB) = GPIO_PIN_14;
		else GPIO_BC(GPIOB) = GPIO_PIN_14;

		//usart_data_transmit(USART0, 0x55);
		//printf("adc_buff_[5] = %05d; adc_buff_[6] = %05d adc_buff_[1] = %05d; adc_buff_[2] = %05d\r\n", adc_buff_[5], adc_buff_[6], adc_buff_[1], adc_buff_[2]);
		//printf("reg_func4[0] = %08X( %02x ) reg_func4[1] = %08X( %02x ) reg_func4[2] = %08X( %02x ) reg_func4[0] = %08X( %02x )\r\n", (int)reg_func4[0], (char)(*(reg_func4[0])), (int)reg_func4[1],(char)(*(reg_func4[1])), (int)reg_func4[2], (char)(*(reg_func4[2])), (int)reg_func4[3], (char)(*(reg_func4[3])));
		//printf("&reg_func4[0] = %08X &reg_func4[1] = %08X &reg_func4[2] = %08X &reg_func4[3] = %08X\r\n", (int)&reg_func4[0], (int)&reg_func4[1],(int)&reg_func4[2], (int)&reg_func4[3]);
		//printf("*(0x20002184) = %08X\r\n", (int)(*((unsigned char*)0x20002184)));
		printf("reg_func4[0] = %08X   &reg_func4[0] = %08X   *(0x20002184) = %08X   *(0x20002188) = %08X   *(0x200040CF) = %02X   *(0x200040CE) = %02X\r\n", (int)reg_func4[0], (int)&reg_func4[0], (int)(*((unsigned char**)0x20002184)), (int)(*((unsigned char**)0x20002188)), (char)(*((unsigned char*)0x200040cf)), (char)(*((unsigned char*)0x200040ce)));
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
///			memo_read();
///			}
///		LPC_GPIO1->FIODIR|=(1UL<<26);
///		matemat();
		
///		rele_hndl();
///		if(!bRESET_EXT_WDT)avar_hndl();
///		zar_superviser_drv();
///		snmp_data();
		//LPC_GPIO1->FIODIR|=(1UL<<31);
		//LPC_GPIO1->FIOPIN^=(1UL<<31);

		//#ifdef UKU_FSO
		//plazma_fso++;
		//putchar_sc16is700(0x55);
		//#endif 
		can_bps_out(0,0,0xed,4,5,6,7,8);
  		}
		 
	if(b2Hz)
		{
		b2Hz=0;
		ad7705_drv();
		calendar_hndl();
		time_hndl();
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
		
		plazma_SS++;
		//can_rx_plazma++;
///		bat_flag();	 
	    #if defined UKU_6U || defined UKU_220_IPS_TERMOKOMPENSAT  || defined UKU_220_V2 
		rki_zapros=1;//o_14 
		if(NUMLVBD) lvbd_zapros=1; //o_15
		if(num_net_in) net_in_zapros=1;	 //o_15
		if(NUMBDR) bdr_zapros=1; //o_15 
	    if(NUMENMV>0 && NUMENMV<9 && enmv_puts_en==0)  { //o_13 
			if(delay_enmv_puts>10) modbus_zapros_DI();
			else ++delay_enmv_puts;	// задержка при включении
		}
		#endif		
		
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
///		beep_hndl();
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
		outVoltContrHndl();
		vent_resurs_hndl();
		

		ips_current_average_hndl();	  	//процедура выравнивания токов между комплектами ЗВУ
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

