
#define OID_ENTERPRISE 	OID0(1,3), 6, 1, 4, 1, 130, 131, 31

#define OID_DEVICE 		14

#define DISPLAY_DEVICE_INFO			1
#define DISPLAY_DEVICE_INFO_CODE			1
#define DISPLAY_DEVICE_INFO_SERIAL			2
#define DISPLAY_DEVICE_INFO_LOCATION 		3
#define DISPLAY_DEVICE_INFO_NUMOFBAT 		4
#define DISPLAY_DEVICE_INFO_NUMOFBPS 		5
#define DISPLAY_DEVICE_INFO_NUMOFINV 		6
#define DISPLAY_DEVICE_INFO_NUMOFAVT 		7
#define DISPLAY_DEVICE_INFO_NUMOFDT 		8
#define DISPLAY_DEVICE_INFO_NUMOFSK 		9
#define DISPLAY_DEVICE_INFO_NUMOFEVENTS		10
#define DISPLAY_DEVICE_INFO_MODEL_NAME		11

#define DISPLAY_MAINS_POWER			2
#define DISPLAY_MAINS_POWER_VOLTAGE		1
#define DISPLAY_MAINS_POWER_FREQUENCY		2
#define DISPLAY_MAINS_POWER_STATUS			3
#define DISPLAY_MAINS_POWER_ALARM			4
#define DISPLAY_MAINS_POWER_VOLTAGE_PHASEA	5
#define DISPLAY_MAINS_POWER_VOLTAGE_PHASEB	6
#define DISPLAY_MAINS_POWER_VOLTAGE_PHASEC	7
#define DISPLAY_MAINS_ENERGY_SRC			8
#define DISPLAY_MAINS_ENERGOMETR_VOLT		8
#define DISPLAY_MAINS_ENERGOMETR_CURR		9
#define DISPLAY_MAINS_ENERGOMETR_POWER		10


#define DISPLAY_LOAD				3
#define DISPLAY_LOAD_VOLTAGE				1
#define DISPLAY_LOAD_CURRENT				2

#define DISPLAY_PSU					4
#define DISPLAY_PSU_ENTRY_NUMBER			1,1
#define DISPLAY_PSU_ENTRY_VOLTAGE 			1,2
#define DISPLAY_PSU_ENTRY_CURRENT			1,3
#define DISPLAY_PSU_ENTRY_TEMPERATURE		1,4
#define DISPLAY_PSU_ENTRY_STATUS			1,5
#define DISPLAY_PSU_ENTRY_VENTRESURS		1,6

#define DISPLAY_BAT					5
#define DISPLAY_BAT_NUMBER				1,1
#define DISPLAY_BAT_VOLTAGE				1,2
#define DISPLAY_BAT_CURRENT				1,3
#define DISPLAY_BAT_TEMPERATURE			1,4
#define DISPLAY_BAT_CAPACITY				1,5
#define DISPLAY_BAT_CHARGE				1,6
#define DISPLAY_BAT_STATUS				1,7
#define DISPLAY_BAT_FLAG				1,8
#define DISPLAY_BAT_REMTIME				1,9
#define DISPLAY_BAT_PART_VOLTAGE		1,10

#define DISPLAY_SPEC				6
#define DISPLAY_SPEC_STAT				1
#define DISPLAY_SPEC_COMMAND				2

#define DISPLAY_SPEC_TRAP_MESSAGE			5
#define DISPLAY_SPEC_TRAP_VALUE_0			6
#define DISPLAY_SPEC_TRAP_VALUE_1			7
#define DISPLAY_SPEC_TRAP_VALUE_2			8


#define DISPLAY_INV					14
#define DISPLAY_INV_ENTRY_NUMBER			1,1
#define DISPLAY_INV_ENTRY_VOLTAGE 			1,2
#define DISPLAY_INV_ENTRY_CURRENT			1,3
#define DISPLAY_INV_ENTRY_TEMPERATURE		1,4
#define DISPLAY_INV_ENTRY_STATUS			1,5

#define LCD_SIZE 200

#define SNMP_COMMAND				8
#define COMMAND_ANSWER					1
#define COMMAND_PARAMETR					2

#define SYSPARAMS					10
#define SYSPARAMSSOUNDALARMEN				1
#define SYSPARAMSALARMAUTODISABLE			2
#define SYSPARAMS_BAT_TEST_TIME			3
#define SYSPARAMS_U_MAX					4
#define SYSPARAMS_U_MIN					5
#define SYSPARAMS_U_0_GRAD				6
#define SYSPARAMS_U_20_GRAD				7 
#define SYSPARAMS_U_SIGN					8
#define SYSPARAMS_U_MIN_POWER				9
#define SYSPARAMS_U_WITHOUT_BAT			10
#define SYSPARAMS_IBK					11
#define SYSPARAMS_IZMAX					12
#define SYSPARAMS_IMAX					13
#define SYSPARAMS_IMIN					14
#define SYSPARAMS_UVZ					15
#define SYSPARAMS_TZAS					16
#define SYSPARAMS_TSIGN_BAT				17
#define SYSPARAMS_TMAX_BAT				18
#define SYSPARAMS_TSIGN_BPS				19
#define SYSPARAMS_TMAX_BPS				20	
#define SYSPARAMS_BAT_PART_ALARM			21
#define SYSPARAMS_POWER_CNT_ADRESS			22
#define SYSPARAMS_U_IPS_SET					23
#define SYSPARAMS_U_OUT_KONTR_MAX			24
#define SYSPARAMS_U_OUT_KONTR_MIN			25
#define SYSPARAMS_U_OUT_KONTR_DELAY			26
#define SYSPARAMS_VZ_U						27
#define SYSPARAMS_VZ_I_MAX					28
#define SYSPARAMS_VZ_TIME					29
#define SYSPARAMS_VZ_VENTBLOCKING			30
#define SYSPARAMS_SPZ_I_MAX					31
#define SYSPARAMS_SPZ_U						32
#define SYSPARAMS_SPZ_TIME					33
#define SYSPARAMS_SPZ_AVT_EN				34
#define SYSPARAMS_SPZ_AVT_DELTA				35
#define SYSPARAMS_SPZ_BLOCK_EN_SRC			36
#define SYSPARAMS_SPZ_BLOCK_SIGN			37
#define SYSPARAMS_SPZ_VENTBLOCKING			38
#define SYSPARAMS_U_MAX_POWER				39	 //o_10

#define DISPLAY_AVT					11
#define DISPLAY_AVT_ENTRY_NUMBER			1,1
#define DISPLAY_AVT_ENTRY_STAT 			1,2

#define DISPLAY_ENERGY				12
#define DISPLAY_ENERGY_VVOD_PHASE_A		1
#define DISPLAY_ENERGY_VVOD_PHASE_B		2
#define DISPLAY_ENERGY_VVOD_PHASE_C		3
#define DISPLAY_ENERGY_PES_PHASE_A			4
#define DISPLAY_ENERGY_PES_PHASE_B			5
#define DISPLAY_ENERGY_PES_PHASE_C			6
#define DISPLAY_ENERGY_TOTAL_ENERGY			7
#define DISPLAY_ENERGY_CURRENT_ENERGY		8
#define DISPLAY_ENERGY_INPUT_VOLTAGE		9


#define DISPLAY_SK					15
#define DISPLAY_SK_ENTRY_NUMBER			1,1
#define DISPLAY_SK_AKTIVITY	 			1,2
#define DISPLAY_SK_ALARM_AKTIVITY 			1,3
#define DISPLAY_SK_ALARM 	 			1,4

#define DISPLAY_DT					17
#define DISPLAY_DT_ENTRY_NUMBER			1,1
#define DISPLAY_DT_TEMPER	 			1,2
#define DISPLAY_DT_ERROR 				1,3

#define DISPLAY_MAKB				16
#define DISPLAY_MAKB_ENTRY_NUMBER			1,1
#define DISPLAY_MAKB_CONNECT_STATUS		1,2
#define DISPLAY_MAKB_VOLTAGE0				1,3
#define DISPLAY_MAKB_VOLTAGE1				1,4
#define DISPLAY_MAKB_VOLTAGE2				1,5
#define DISPLAY_MAKB_VOLTAGE3				1,6
#define DISPLAY_MAKB_VOLTAGE4				1,7
#define DISPLAY_MAKB_TEMPER0				1,8
#define DISPLAY_MAKB_TEMPER1				1,9
#define DISPLAY_MAKB_TEMPER2				1,10
#define DISPLAY_MAKB_TEMPER3				1,11
#define DISPLAY_MAKB_TEMPER4				1,12
#define DISPLAY_MAKB_TEMPER0_STAT			1,13
#define DISPLAY_MAKB_TEMPER1_STAT			1,14
#define DISPLAY_MAKB_TEMPER2_STAT			1,15
#define DISPLAY_MAKB_TEMPER3_STAT			1,16
#define DISPLAY_MAKB_TEMPER4_STAT			1,17

#define DISPLAY_LAKB				18
#define DISPLAY_LAKB_ENTRY_NUMBER			1,1
#define DISPLAY_LAKB_MAX_CELL_VOLTAGE		1,2
#define DISPLAY_LAKB_MIN_CELL_VOLTAGE		1,3
#define DISPLAY_LAKB_MAX_CELL_TEMPERATURE	1,4
#define DISPLAY_LAKB_MIN_CELL_TEMPERATURE	1,5
#define DISPLAY_LAKB_VOLTAGE				1,6
#define DISPLAY_LAKB_CH_CURR				1,7
#define DISPLAY_LAKB_DSCH_CURR				1,8
#define DISPLAY_LAKB_RAT_CAP				1,9
#define DISPLAY_LAKB_SOH					1,10
#define DISPLAY_LAKB_SOC					1,11	
#define DISPLAY_LAKB_CCLV					1,12
#define DISPLAY_LAKB_RBT					1,13
#define DISPLAY_LAKB_FLAGS1					1,14
#define DISPLAY_LAKB_FLAGS2					1,15
#define DISPLAY_LAKB_CELL_TEMPERATURE_1		1,16
#define DISPLAY_LAKB_CELL_TEMPERATURE_2		1,17
#define DISPLAY_LAKB_CELL_TEMPERATURE_3		1,18
#define DISPLAY_LAKB_CELL_TEMPERATURE_4		1,19
#define DISPLAY_LAKB_CELL_TEMPERATURE_AMBIENT	1,20
#define DISPLAY_LAKB_CELL_TEMPERATURE_POWER		1,21
#define DISPLAY_LAKB_CHARGE_AND_DISCHARGE_CURRENT_ALARM_STATUS		1,22
#define DISPLAY_LAKB_BATTERY_TOTAL_VOLTAGE_ALARM_STATUS				1,23
#define DISPLAY_LAKB_CUSTOM_ALARM_QUANTITY							1,24
#define DISPLAY_LAKB_BALANCED_EVENT_CODE							1,25
#define DISPLAY_LAKB_VOLTAGE_EVENT_CODE								1,26
#define DISPLAY_LAKB_TEMPERATURE_EVENT_CODE							1,27
#define DISPLAY_LAKB_CURRENT_EVENT_CODE								1,28
#define DISPLAY_LAKB_FET_STATUS_CODE								1,29
#define DISPLAY_LAKB_BALANCED_STATUS_CODE							1,30
#define DISPLAY_LAKB_SYSTEM_STATUS_CODE								1,31
#define DISPLAY_LAKB_DAMP1				1,32
#define DISPLAY_LAKB_DAMP2				1,33
#define DISPLAY_LAKB_DAMP3				1,34
#define DISPLAY_LAKB_DAMP4				1,35
#define DISPLAY_LAKB_DAMP5				1,36

#define DISPLAY_KLIMAT				20
#define DISPLAY_KLIMAT_WARM_SIGNAL		1
#define DISPLAY_KLIMAT_COOL_SIGNAL		2
#define DISPLAY_KLIMAT_WARM_ON_TEMPER	3
#define DISPLAY_KLIMAT_WARM_OFF_TEMPER	4
#define DISPLAY_KLIMAT_WARM_Q			5
#define DISPLAY_KLIMAT_COOL_100_TEMPER	6
#define DISPLAY_KLIMAT_COOL_80_TEMPER	7
#define DISPLAY_KLIMAT_COOL_60_TEMPER	8
#define DISPLAY_KLIMAT_COOL_40_TEMPER	9
#define DISPLAY_KLIMAT_COOL_20_TEMPER	10
#define DISPLAY_KLIMAT_COOL_100_DTEMPER	11
#define DISPLAY_KLIMAT_COOL_80_DTEMPER	12
#define DISPLAY_KLIMAT_COOL_60_DTEMPER	13
#define DISPLAY_KLIMAT_COOL_40_DTEMPER	14
#define DISPLAY_KLIMAT_COOL_20_DTEMPER	15
#define DISPLAY_KLIMAT_WARM_STAT		16
#define DISPLAY_KLIMAT_INT_VENT_PWM_STAT	17
#define DISPLAY_KLIMAT_EXT_VENT_PWM_STAT	18

#define DISPLAY_ENMV				21  //o_2
#define DISPLAY_ENMV_NUMBER		   1,1  //o_2
#define DISPLAY_ENMV_DATA_1		   1,2  //o_2  //o_12
#define DISPLAY_ENMV_DATA_2		   1,3         //o_12
#define DISPLAY_ENMV_DATA_3		   1,4         //o_12
#define DISPLAY_ENMV_DATA_4		   1,5         //o_12
#define DISPLAY_ENMV_DATA_5		   1,6         //o_12
#define DISPLAY_ENMV_DATA_6		   1,7         //o_12
#define DISPLAY_ENMV_DATA_7		   1,8         //o_12
#define DISPLAY_ENMV_DATA_8		   1,9         //o_12	

#define DISPLAY_RKI					22  

#define DISPLAY_RKI_SK				23
#define DISPLAY_RKI_SK_NUMBER		1,1
#define DISPLAY_RKI_SK_DATA			1,2
#define DISPLAY_RKI_SK_ERROR		1,3

#define DISPLAY_RKI_DDT				24
#define DISPLAY_RKI_DDT_NUMBER		1,1
#define DISPLAY_RKI_DDT_NUM_ALARM	1,2
#define DISPLAY_RKI_DDT_ALARM		1,3
#define DISPLAY_RKI_DDT_Rplus		1,4
#define DISPLAY_RKI_DDT_Rminus		1,5
#define DISPLAY_RKI_DDT_Rparal		1,6

#define COMMAND_OK		0x5555
#define COMAND_FAIL		0xaaaa
#define COMMAND_INVALID	0xeeee
#define WRONG_PARAMETER	0xeeef

#define SNMP_BPS_DISABLE		5
#define SNMP_BPS_UNDISABLE	8
#define SNMP_SPEC_VZ		3
#define SNMP_SPEC_KE		4
#define SNMP_SPEC_DISABLE	7
#define SNMP_SPEC_SPZ		13


#define DISPLAY_LOG					9
#define DISPLAY_LOG_ENTRY_EVENTS 			1,1
//#define DISPLAY_LOG_ENTRY_EVENTS 			1,1

//o_12_s
#define DISPLAY_LVBD						25 
#define DISPLAY_LVBD_STATUS					1,0
#define DISPLAY_LVBD_Uips					2,0
#define DISPLAY_LVBD_Uakb					3,0
#define DISPLAY_LVBD_Uips_enable			4,0
#define DISPLAY_LVBD_Uakb_enable			5,0
#define DISPLAY_LVBD_U_disable				6,0
#define DISPLAY_LVBD_U_disable_alarm		7,0
#define DISPLAY_LVBD_DELAY					8,0
//o_12_e



extern char snmp_community[10];
extern char snmp_web_passw[4];

//Информация об устройстве
extern unsigned int snmp_device_code;
extern signed 	   snmp_sernum;
extern signed short snmp_sernum_lsb;
extern signed short snmp_sernum_msb;
extern char 	   snmp_location[100];
extern signed short snmp_numofbat;
extern signed short snmp_numofbps;
extern signed short snmp_numofinv;
extern signed short snmp_numofavt;
extern signed short snmp_numofdt;
extern signed short snmp_numofsk;
extern signed short snmp_numofevents;

//Состояние первичной сети
extern signed short snmp_mains_power_voltage;
extern signed short snmp_mains_power_frequency;
extern signed short snmp_mains_power_status;
extern signed short snmp_mains_power_alarm;
extern signed short snmp_mains_power_voltage_phaseA;
extern signed short snmp_mains_power_voltage_phaseB;
extern signed short snmp_mains_power_voltage_phaseC;

//Состояние нагрузки
extern signed short snmp_load_voltage;
extern signed short snmp_load_current;

//Состояние БПСов
extern signed short snmp_bps_number[8];
extern signed short snmp_bps_voltage[8];
extern signed short snmp_bps_current[8];
extern signed short snmp_bps_temperature[8];
extern signed short snmp_bps_stat[8];

//Состояние инверторов
extern signed short snmp_inv_number[3];
extern signed short snmp_inv_voltage[3];
extern signed short snmp_inv_current[3];
extern signed short snmp_inv_temperature[3];
extern signed short snmp_inv_stat[3];

//Состояние Батарей
extern signed short snmp_bat_number[2];
extern signed short snmp_bat_voltage[2];
extern signed short snmp_bat_part_voltage[2];
extern signed short snmp_bat_current[2];
extern signed short snmp_bat_temperature[2];
extern signed short snmp_bat_capacity[2];
extern signed short snmp_bat_charge[2];
extern signed short snmp_bat_status[2];
extern signed short snmp_bat_rem_time[2];
extern signed short snmp_bat_flag[2];
extern signed short snmp_bat_flag_puts[2];


//Мониторы состояния Батарей
extern signed short snmp_makb_number[4];
extern signed short snmp_makb_connect_status[4];
extern signed short snmp_makb_voltage0[4];
extern signed short snmp_makb_voltage1[4];
extern signed short snmp_makb_voltage2[4];
extern signed short snmp_makb_voltage3[4];
extern signed short snmp_makb_voltage4[4];
extern signed short snmp_makb_temper0[4];
extern signed short snmp_makb_temper1[4];
extern signed short snmp_makb_temper2[4];
extern signed short snmp_makb_temper3[4];
extern signed short snmp_makb_temper4[4];
extern signed short snmp_makb_temper0_stat[4];
extern signed short snmp_makb_temper1_stat[4];
extern signed short snmp_makb_temper2_stat[4];
extern signed short snmp_makb_temper3_stat[4];
extern signed short snmp_makb_temper4_stat[4];
extern signed short snmp_bat_voltage[2];
extern signed short snmp_bat_current[2];
extern signed short snmp_bat_temperature[2];
extern signed short snmp_bat_capacity[2];
extern signed short snmp_bat_charge[2];
extern signed short snmp_bat_status[2]; 

//Спецфункции
//Спецфункции
extern signed short snmp_spc_stat;
extern char snmp_spc_trap_message[100];
extern signed short snmp_spc_trap_value_0,snmp_spc_trap_value_1,snmp_spc_trap_value_2;

//Состояние силовых вводов
extern signed short snmp_energy_vvod_phase_a;
extern signed short snmp_energy_vvod_phase_b;
extern signed short snmp_energy_vvod_phase_c;
extern signed short snmp_energy_pes_phase_a;
extern signed short snmp_energy_pes_phase_b;
extern signed short snmp_energy_pes_phase_c;
extern signed short snmp_energy_input_voltage;

//Показания счетчика
extern signed long snmp_energy_total_energy;
extern signed short snmp_energy_current_energy;

//Состояние сухих контактов
extern signed char snmp_sk_number[4];
extern signed char snmp_sk_aktiv[4];
extern signed char snmp_sk_alarm_aktiv[4];
extern signed char snmp_sk_alarm[4];
extern char snmp_sk_name[4][20];

//Состояние датчиков температур
extern signed char snmp_dt_number[3];
extern signed short snmp_dt_temper[3];
extern signed char snmp_dt_error[3];

//Состояние автоматов
extern signed char snmp_avt_number[12];
extern signed char snmp_avt_stat[12];

//Команды
extern signed short snmp_command;
extern signed short snmp_command_parametr;

//Журнал аварий
extern char snmp_log[64][128];

//Установочные параметры
extern signed short snmp_main_bps;
extern signed short snmp_zv_en;
extern signed short snmp_alarm_auto_disable;
extern signed short snmp_bat_test_time;
extern signed short snmp_u_max;
extern signed short snmp_u_min;
extern signed short snmp_u_0_grad;
extern signed short snmp_u_20_grad;
extern signed short snmp_u_sign;
extern signed short snmp_u_min_power;
extern signed short snmp_u_max_power;	 //o_10
extern signed short snmp_u_withouth_bat;
extern signed short snmp_control_current;
extern signed short snmp_max_charge_current;
extern signed short snmp_max_current;
extern signed short snmp_min_current;
extern signed short snmp_uvz;
extern signed short snmp_max_current_koef;
extern signed short snmp_max_current_koef;
extern signed short snmp_up_charge_koef;
extern signed short snmp_powerup_psu_timeout;
extern signed short snmp_max_temperature;
extern signed short snmp_tsign_bat; 
extern signed short snmp_tmax_bat;
extern signed short snmp_tsign_bps;
extern signed short snmp_tmax_bps;
extern signed short snmp_bat_part_alarm;
extern signed short snmp_power_cnt_adress;

//Климат-контроль
extern signed short snmp_klimat_box_temper;
extern signed short snmp_klimat_settings_box_alarm;
extern signed short snmp_klimat_settings_vent_on;
extern signed short snmp_klimat_settings_vent_off;
extern signed short snmp_klimat_settings_warm_on;
extern signed short snmp_klimat_settings_warm_off;
extern signed short snmp_klimat_settings_load_on;
extern signed short snmp_klimat_settings_load_off;
extern signed short snmp_klimat_settings_batt_on;
extern signed short snmp_klimat_settings_batt_off;

//Внешние датчики температуры
extern signed short snmp_dt_ext;
extern signed short snmp_dt_msan;
extern signed short snmp_dt_epu;

//Литиевые батареи
extern short snmp_lakb_number[7];				//Номер ЛАКБ
extern short snmp_lakb_voltage[7];				//Напряжение ЛАКБ
extern short snmp_lakb_max_cell_voltage[7];		//Максимальное напряжение ячейки ЛАКБ
extern short snmp_lakb_min_cell_voltage[7];		//Минимальное напряжение ячейки ЛАКБ
extern short snmp_lakb_max_cell_temperature[7];	//Максимальная температура ячейки ЛАКБ
extern short snmp_lakb_min_cell_temperature[7];	//Минимальная температура ячейки ЛАКБ
extern short snmp_lakb_ch_curr[7];				//Ток заряда ЛАКБ
extern short snmp_lakb_dsch_curr[7];			//Ток разряда ЛАКБ
extern short snmp_lakb_rat_cap[7];				//Номинальная емкость ЛАКБ
extern short snmp_lakb_soh[7];				//Остаточная емкость ЛАКБ
extern short snmp_lakb_soc[7];				//Заряд ЛАКБ
extern short snmp_lakb_cclv[7];  				//Максимальный ток заряда ЛАКБ
extern short snmp_lakb_rbt[7];				//Оцениваемое время работы ЛАКБ
extern short snmp_lakb_flags1[7];				//Первый флаг состояния ЛАКБ
extern short snmp_lakb_flags2[7];				//Второй флаг состояния ЛАКБ
extern char snmp_lakb_damp1[3][150];				//Первая строка передаваемого дампа
extern char snmp_lakb_damp2[100];				//Первая строка передаваемого дампа
extern signed char	snmp_lakb_cell_temperature_1[3];		//Температура 1-й ячейки ЛАКБ(ZTT)
extern signed char	snmp_lakb_cell_temperature_2[3];		//Температура 2-й ячейки ЛАКБ(ZTT)
extern signed char	snmp_lakb_cell_temperature_3[3];		//Температура 3-й ячейки ЛАКБ(ZTT)
extern signed char	snmp_lakb_cell_temperature_4[3];		//Температура 4-й ячейки ЛАКБ(ZTT)
extern signed char	snmp_lakb_cell_temperature_ambient[3];	//Температура окружающая ЛАКБ(ZTT)
extern signed char	snmp_lakb_cell_temperature_power[3];	//Температура силовой части ЛАКБ(ZTT)

//Установки климатконтроля для TELECORE2017
extern signed char	snmp_warm_sign;				//^^номер первого бпса 
extern signed char	snmp_cool_sign;				//^^номер первого бпса 
extern signed char	snmp_warm_on_temper;		//^^номер первого бпса 
extern signed char	snmp_warm_off_temper;		//^^номер первого бпса 
extern signed char	snmp_warm_q;				//^^номер первого бпса 
extern signed char	snmp_cool_100_temper;		//^^номер первого бпса 
extern signed char	snmp_cool_80_temper;		//^^номер первого бпса 
extern signed char	snmp_cool_60_temper;		//^^номер первого бпса 
extern signed char	snmp_cool_40_temper;		//^^номер первого бпса 
extern signed char	snmp_cool_20_temper;		//^^номер первого бпса 
extern signed char	snmp_cool_100_dtemper;		//^^номер первого бпса 
extern signed char	snmp_cool_80_dtemper;		//^^номер первого бпса 
extern signed char	snmp_cool_60_dtemper;		//^^номер первого бпса 
extern signed char	snmp_cool_40_dtemper;		//^^номер первого бпса 
extern signed char	snmp_cool_20_dtemper;		//^^номер первого бпса 
extern signed char 	snmp_warm_stat;				//^^
//Данные с модуля дискретных входов ЭНМВ-1	    //o_2
extern unsigned char enmv_on[8]; // если 1, то есть связь с соответствующем модулем	 //o_12
extern unsigned char snmp_enmv_number[64];  //o_2
extern unsigned char snmp_enmv_data[64][8]; //данные с модуля     //o_2 	//o_12
extern unsigned char enmv_data_pred[8][8], enmv_data[8][8]; //данные с модуля текущие и предыдущие  // o_7	 //o_12
 
//-----------------------------------------------
void snmp_data (void);
void snmp_sernum_write (int mode); 
void snmp_location_write (int mode);
void snmp_command_execute (int mode);
void event2snmp(char num);
void snmp_main_bps_write (int mode);
void snmp_zv_on_write (int mode);
void snmp_alarm_auto_disable_write (int mode);
void snmp_bat_test_time_write (int mode);
void snmp_u_max_write (int mode);
void snmp_u_min_write (int mode);
void snmp_u_ips_set_write (int mode);
void snmp_u_0_grad_write (int mode);
void snmp_u_20_grad_write (int mode);
void snmp_u_sign_write (int mode);
void snmp_u_min_power_write (int mode);
void snmp_u_withouth_bat_write (int mode);
void snmp_u_max_power_write (int mode);	 //o_10
void snmp_control_current_write (int mode);
void snmp_max_charge_current_write (int mode);
void snmp_max_current_write (int mode);
void snmp_min_current_write (int mode);
void snmp_up_charge_koef_write (int mode);
void snmp_powerup_psu_timeout_write (int mode);
void snmp_max_temperature_write (int mode);
void event2snmp(char num);
void snmp_trap_send(char* str, signed short in0, signed short in1, signed short in2);
void snmp_alarm_aktiv_write1(int mode);
void snmp_alarm_aktiv_write2(int mode);
void snmp_alarm_aktiv_write3(int mode);
void snmp_alarm_aktiv_write4(int mode);
void snmp_klimat_settings_box_alarm_write(int mode);
void snmp_klimat_settings_vent_on_write(int mode);
void snmp_klimat_settings_vent_off_write(int mode);
void snmp_klimat_settings_warm_on_write(int mode);
void snmp_klimat_settings_warm_off_write(int mode);
void snmp_klimat_settings_load_on_write(int mode);
void snmp_klimat_settings_load_off_write(int mode);
void snmp_klimat_settings_batt_on_write(int mode);
void snmp_klimat_settings_batt_off_write(int mode);
void snmp_tsign_bat_write(int mode);
void snmp_tmax_bat_write(int mode);
void snmp_tsign_bps_write(int mode);
void snmp_tmax_bps_write(int mode);
void snmp_bat_part_alarm_write(int mode);
void snmp_power_cnt_adress_write(int mode);
//void snmp_uvz_write(int mode);
void snmp_warm_sign_write(int mode);
void snmp_cool_sign_write(int mode);
void snmp_warm_on_temper_write(int mode);
void snmp_warm_off_temper_write(int mode);
void snmp_warm_q_write(int mode);
void snmp_cool_100_temper_write(int mode);
void snmp_cool_80_temper_write(int mode);
void snmp_cool_60_temper_write(int mode);
void snmp_cool_40_temper_write(int mode);
void snmp_cool_20_temper_write(int mode);
void snmp_cool_100_dtemper_write(int mode);
void snmp_cool_80_dtemper_write(int mode);
void snmp_cool_60_dtemper_write(int mode);
void snmp_cool_40_dtemper_write(int mode);
void snmp_cool_20_dtemper_write(int mode);
void snmp_u_out_kontr_max_write (int mode);
void snmp_u_out_kontr_min_write (int mode);
void snmp_u_out_kontr_delay_write (int mode);
void snmp_uvz_write (int mode);
void snmp_imax_vz_write (int mode);
void snmp_vz_hr_write (int mode);
void snmp_vz_ch_vent_block_write (int mode);
void snmp_spz_i_max_write (int mode);
void snmp_spz_u_write (int mode);
void snmp_spz_time_write (int mode);
void snmp_spz_avt_en_write (int mode);
void snmp_spz_delta_write (int mode);
void snmp_spz_block_en_src_write (int mode);
void snmp_spz_block_log_write (int mode);
void snmp_spz_vent_block_write (int mode);
//o_12_s
void snmp_LVBD_Uload_rele_en (int mode);
void snmp_LVBD_Uakb_rele_en (int mode);
void snmp_LVBD_porog_U1 (int mode);
void snmp_LVBD_porog_U2 (int mode);
void snmp_LVBD_num_meas (int mode);
//o_12_e




 
