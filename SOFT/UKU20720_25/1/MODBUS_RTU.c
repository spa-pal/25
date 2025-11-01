/*Временно закомментировано все что /\*\!!!
46-69
73-96
216
619-624
814-820
958-976
983-1077
*/

unsigned char NULL_0=0;

#include "MODBUS_RTU.h"
#include "main.h"
#include "stdint.h"
#include "rtc.h"
#include "modbus.h"
//#include <lpc17xx.h>
#include "eeprom_map.h"
//#include "control.h"
//#include "MODBUS_func3.h"
//#include "MODBUS_func4.h"
//#include "sc16is7xx.h"
#include "snmp_data_file.h"
//#include "uart0.h"
#include "25lc640.h"
#include "gd32f20x.h"

unsigned char mb_rtu_func;
unsigned long mb_rtu_start_adr;
unsigned char mb_rtu_num, mb_rtu_num_send;
unsigned short mb_data_1, mb_data_2, crc_f;


//-----------------------------------------------
// вычисление CRC побайтно, результат в unsigned short crc_f
//перед вычислением сделать crc_f=0xFFFF;
void crc_calc_f( unsigned short data)
{
  short i;
  crc_f ^= data;
  for ( i = 8; i != 0; i--){ 
      	if ((crc_f & 0x0001) != 0) { crc_f >>= 1; crc_f ^= 0xA001;}
      	else  crc_f >>= 1;
  }
  
}
//-----------------------------------------------
//-----------------------------------------------
//o_12_s
void modbus_zapros_DI (void){	 
unsigned short crc_temp;
unsigned char i_cnt;
	if(cnt_enmv_modbus_adress<(NUMENMV-1)) ++cnt_enmv_modbus_adress;
	else cnt_enmv_modbus_adress=0;

	if(enmv_on[cnt_enmv_modbus_adress]<10) ++enmv_on[cnt_enmv_modbus_adress];
   	else {
		for (i_cnt=0;i_cnt<64;i_cnt++) snmp_enmv_data[i_cnt][cnt_enmv_modbus_adress]=0xFF;
		for (i_cnt=0;i_cnt<8;i_cnt++) {enmv_data[i_cnt][cnt_enmv_modbus_adress]=0; enmv_data_pred[i_cnt][cnt_enmv_modbus_adress]=0;}
	}

	modbus_tx_buffer[0]=enmv_modbus_adress[cnt_enmv_modbus_adress];
	modbus_tx_buffer[1]=1;
	modbus_tx_buffer[2]=0;
	modbus_tx_buffer[3]=0;
	modbus_tx_buffer[4]=0;
	modbus_tx_buffer[5]=64;
	crc_temp=CRC16_2(modbus_tx_buffer,6);
	modbus_tx_buffer[6]=(char)crc_temp;
	modbus_tx_buffer[7]=crc_temp>>8;
	//sc16is700RecieveDisableFlag=1; //запретить прием во время отправки
	//sc16is700_wr_buff_ptr(CS16IS7xx_THR, modbus_tx_buffer, 8);//отправить запрос на блок ДВ
	modbus_transmit_frame(modbus_tx_buffer,8);	
} 

//-----------------------------------------------
/*!!!
void modbus_puts (void) {
	mb_data_1=((unsigned short)modbus_rx_buffer[2]<<8)+modbus_rx_buffer[3];
	mb_data_2=((unsigned short)modbus_rx_buffer[4]<<8)+modbus_rx_buffer[5];
	mb_rtu_func=modbus_rx_buffer[1];
	if(mb_rtu_func==6){
		sc16is700RecieveDisableFlag=1; //запретить прием во время отправки
	 	sc16is700_wr_buff_ptr(CS16IS7xx_THR, modbus_rx_buffer, 8);//отправить подтверждение получения
	 	analiz_func6(mb_data_1, mb_data_2);				
	}
	else if(mb_rtu_func==3 || mb_rtu_func==4){
		if(mb_data_2<=127 && mb_data_2>0){
			mb_rtu_start_adr=mb_data_1;
			mb_rtu_start_adr=mb_rtu_start_adr*2;  //адрес в таблице			
			mb_rtu_num=(unsigned char)(mb_data_2<<1);
			if((mb_rtu_start_adr+mb_rtu_num) <=0x20000UL){
				mb_rtu_num_send=0;
		   		if(mb_rtu_func==3) wr_reg_func3(mb_rtu_start_adr, mb_rtu_start_adr+mb_rtu_num);
				if(mb_rtu_func==4) wr_reg_func4();
			}
			else mb_rtu_num=0;
		} 
	}
}*/
//-----------

void analiz_func6(unsigned short mbadr, unsigned short mbdat){
			if(mbadr==11)		//Установка времени 
				{
				RTC_YEAR=(uint16_t)mbdat;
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
			else if(mbadr==12)		//Установка времени 
				{
				RTC_MONTH=(uint16_t)mbdat;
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
			else if(mbadr==13)		//Установка времени 
				{
				RTC_DAY=(uint16_t)mbdat;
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
			else if(mbadr==14)		//Установка времени 
				{
				uint32_t temp32;
				RTC_HOUR=(uint16_t)mbdat;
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
			else if(mbadr==15)		//Установка времени 
				{
				uint32_t temp32;
				RTC_MIN=(uint16_t)mbdat;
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
			else if(mbadr==16)		//Установка времени 
				{
				uint32_t temp32;
				RTC_SEC=(uint16_t)mbdat;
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
			else if(mbadr==20)		//ток стабилизации для режима стабилизации тока
				{
				if(mbdat<=18)
				lc640_write_int(EE_NUMIST,mbdat);  
				}
			else if(mbadr==21)		//ток стабилизации для режима стабилизации тока
				{
				if((mbdat==0)||(mbdat==1))
				lc640_write_int(EE_PAR,mbdat);  
				}
			else if(mbadr==22)		//ток стабилизации для режима стабилизации тока
				{
				if((mbdat==0)||(mbdat==1))
				lc640_write_int(EE_ZV_ON,mbdat);  
				}
			else if(mbadr==23)		//ток стабилизации для режима стабилизации тока
				{
				if((mbdat==0)||(mbdat==1))
				lc640_write_int(EE_TERMOKOMP,mbdat);  
				}
			else if(mbadr==24)		//ток стабилизации для режима стабилизации тока
				{
				if(/*(mbdat>=0)||*/(mbdat<=20))
				lc640_write_int(EE_UBM_AV,mbdat);  
				}
			else if(mbadr==30)		//напряжение стабилизации для режима стабилизации напряжения
				{
				if((mbdat>0)&&(mbdat<5))mbdat=0;
				else if(mbdat>=60)TBAT=60;
				else TBAT=mbdat;
				lc640_write_int(EE_TBAT,TBAT);

		/*!!!		main_kb_cnt=(TBAT*60)-20;*/
	     		}
			else if(mbadr==31)		//
				{
				lc640_write_int(EE_UMAX,mbdat);
	     		}
			else if(mbadr==32)		//
				{
				lc640_write_int(EE_DU,UB20-mbdat);
	     		}
			else if(mbadr==33)		//
				{
				lc640_write_int(EE_UB0,mbdat);
	     		}
			else if(mbadr==34)		//
				{
				lc640_write_int(EE_UB20,mbdat);
	     		}
			else if(mbadr==35)		//
				{
				lc640_write_int(EE_USIGN,mbdat);
	     		}
			else if(mbadr==36)		//
				{
				lc640_write_int(EE_UMN,mbdat);
	     		}
			else if(mbadr==37)		//
				{
				lc640_write_int(EE_U0B,mbdat);
	     		}
			else if(mbadr==38)		//
				{
				lc640_write_int(EE_IKB,mbdat);
	     		}
			else if(mbadr==39)		//
				{
				lc640_write_int(EE_IZMAX,mbdat);
	     		}
			else if(mbadr==40)		//
				{
				lc640_write_int(EE_IMAX,mbdat);
	     		}
			else if(mbadr==41)		//
				{
				lc640_write_int(EE_IMIN,mbdat);
	     		}
			else if(mbadr==42)		//
				{
				lc640_write_int(EE_UVZ,mbdat);
	     		}
			else if(mbadr==43)		//
				{
				if(mbdat<=3)lc640_write_int(EE_TZAS,mbdat);
	     		}
			else if(mbadr==44)		//
				{
				lc640_write_int(EE_TMAX,mbdat);
	     		}
			else if(mbadr==45)		//
				{
				lc640_write_int(EE_TSIGN,mbdat);
	     		}
			else if(mbadr==46)		//
				{
				lc640_write_int(EE_TBATMAX,mbdat);
	     		}
			else if(mbadr==47)		//
				{
				lc640_write_int(EE_TBATSIGN,mbdat);
	     		}
			else if(mbadr==48)		//
				{
				lc640_write_int(EE_SPEED_CHRG_CURR,mbdat);
	     		}
			else if(mbadr==49)		//
				{
				lc640_write_int(EE_SPEED_CHRG_VOLT,mbdat);
	     		}
			else if(mbadr==50)		//
				{
				lc640_write_int(EE_SPEED_CHRG_TIME,mbdat);
	     		}
			else if(mbadr==51)		//
				{
				lc640_write_int(EE_U_OUT_KONTR_MAX,mbdat);
	     		}
			else if(mbadr==52)		//
				{
				lc640_write_int(EE_U_OUT_KONTR_MIN,mbdat);
	     		}
			else if(mbadr==53)		//
				{
				if((mbdat>=5)&&(mbdat<=100))lc640_write_int(EE_U_OUT_KONTR_DELAY,mbdat);
	     		}
			else if(mbadr==54)		//
				{
				lc640_write_int(EE_UB0,mbdat);
				lc640_write_int(EE_UB20,mbdat);
	     		}
			else if(mbadr==55)		//
				{
				lc640_write_int(EE_UMAXN,mbdat);
	     		}
			else if(mbadr==56)		
				{
				if(mbdat<=3) lc640_write_int(EE_SNTP_ENABLE,mbdat);
	     		}						
			else if(mbadr==57)		
				{
				signed short www=(signed short)mbdat;
				if(www>=-12 && www<=13) lc640_write_int(EE_SNTP_GMT,mbdat);
	     		}						
			else if(mbadr==58)		
				{
				if(mbdat<=255) lc640_write_int(EE_SNTP_IP1,mbdat);
	     		}						
			else if(mbadr==59)		
				{
				if(mbdat<=255) lc640_write_int(EE_SNTP_IP2,mbdat);
	     		}						
			else if(mbadr==60)		
				{
				if(mbdat<=255) lc640_write_int(EE_SNTP_IP3,mbdat);
	     		}						
			else if(mbadr==61)		
				{
				if(mbdat<=255) lc640_write_int(EE_SNTP_IP4,mbdat);
	     		}
			else if(mbadr==62)		
				{
				if(mbdat<=2) lc640_write_int(EE_NUMBAT,mbdat);
	     		}
			else if(mbadr==63)		
				{
				if(mbdat<=3) lc640_write_int(EE_NUMDT,mbdat);
	     		}	
			else if(mbadr==64)		
				{
				if(mbdat==0 || mbdat==2 || mbdat==4) lc640_write_int(EE_NUMMAKB,mbdat);
	     		}
			else if(mbadr==65)		
				{
				if(mbdat<=4) lc640_write_int(EE_NUMSK,mbdat);
	     		}
			else if(mbadr==66)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_NUM_RKI,mbdat);
	     		}
			else if(mbadr==67)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_NUM_NET_IN,mbdat);
	     		}
			else if(mbadr==68)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_NUMBDR,mbdat);
	     		}
			else if(mbadr==69)		
				{
				if(mbdat<9) lc640_write_int(EE_NUMENMV,mbdat);
	     		}
			else if(mbadr==70)		
				{
				if(mbdat>=1 && mbdat<=200) lc640_write_int(EE_BAT_C_POINT_NUM_ELEM,mbdat);
	     		}
			else if(mbadr==71)		
				{
				if(mbdat>=10 && mbdat<=25000) lc640_write_int(EE_BAT_C_POINT_20,mbdat);
	     		}
			else if(mbadr==72)		
				{
				if(mbdat>=10 && mbdat<=21000) lc640_write_int(EE_BAT_C_POINT_10,mbdat);
	     		}
			else if(mbadr==73)		
				{
				if(mbdat>=10 && mbdat<=20000) lc640_write_int(EE_BAT_C_POINT_5,mbdat);
	     		}
			else if(mbadr==74)		
				{
				if(mbdat>=10 && mbdat<=18000) lc640_write_int(EE_BAT_C_POINT_3,mbdat);
	     		}
			else if(mbadr==75)		
				{
				if(mbdat>=10 && mbdat<=16000) lc640_write_int(EE_BAT_C_POINT_1,mbdat);
	     		}
			else if(mbadr==76)		
				{
				if(mbdat>=10 && mbdat<=13000) lc640_write_int(EE_BAT_C_POINT_1_2,mbdat);
	     		}
			else if(mbadr==77)		
				{
				if(mbdat>=10 && mbdat<=8000) lc640_write_int(EE_BAT_C_POINT_1_6,mbdat);
	     		}
			else if(mbadr==78)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_BAT_U_END_20,mbdat);
	     		}
			else if(mbadr==79)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_BAT_U_END_10,mbdat);
	     		}
			else if(mbadr==80)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_BAT_U_END_5,mbdat);
	     		}
			else if(mbadr==81)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_BAT_U_END_3,mbdat);
	     		}
			else if(mbadr==82)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_BAT_U_END_1,mbdat);
	     		}
			else if(mbadr==83)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_BAT_U_END_1_2,mbdat);
	     		}
			else if(mbadr==84)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_BAT_U_END_1_6,mbdat);
	     		}
			else if(mbadr==85)		
				{
				if(mbdat>=10 && mbdat<=100) lc640_write_int(EE_BAT_K_OLD,mbdat);
	     		}		
			else if(mbadr==86)		
				{
				if(mbdat>=15 && mbdat<=250) lc640_write_int(EE_UVENTOFF,mbdat);
	     		}			
			else if(mbadr==87)		
				{
				if(mbdat>=10 && mbdat<=2000) lc640_write_int(EE_IMAX_VZ,mbdat);
	     		}  
			else if(mbadr==88)		
				{
				if(mbdat<=72) lc640_write_int(EE_VZ_HR,mbdat);
	     		}
			else if(mbadr==89)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_VZ_CH_VENT_BLOK,mbdat);
	     		} 
			else if(mbadr==90)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_SPEED_CHRG_AVT_EN,mbdat);
	     		}
			else if(mbadr==91)		
				{
				if(mbdat>0 && mbdat<=100) lc640_write_int(EE_SPEED_CHRG_D_U,mbdat);
	     		}
			else if(mbadr==92)		
				{
				if(mbdat==0 || mbdat==2) lc640_write_int(EE_SPEED_CHRG_BLOCK_SRC,mbdat);
	     		}
			else if(mbadr==93)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_SPEED_CHRG_BLOCK_LOG,mbdat);
	     		}
			else if(mbadr==94)		
				{								
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_SP_CH_VENT_BLOK,mbdat);
	     		}
			else if(mbadr==95)		
				{								
				if(mbdat>=UB20 && mbdat<=2600) lc640_write_int(EE_UZ_U,mbdat);
	     		}
			else if(mbadr==96)		
				{
				if(mbdat>=10 && mbdat<=10000) lc640_write_int(EE_UZ_IMAX,mbdat);
	     		}
			else if(mbadr==97)		
				{
				if(mbdat>=1 && mbdat<=72) lc640_write_int(EE_UZ_T,mbdat);
	     		}					  
			else if(mbadr==98)		
				{
				if(mbdat>=UB20 && mbdat<=3000) lc640_write_int(EE_FZ_U1,mbdat);
	     		}
			else if(mbadr==99)		
				{
				if(mbdat>=10 && mbdat<=1000) lc640_write_int(EE_FZ_IMAX1,mbdat);
	     		}
			// 2 регистра внизу
			else if(mbadr==102)		
				{
				if(mbdat>=1 && mbdat<=10) lc640_write_int(EE_FZ_T1,mbdat);
	     		}
			else if(mbadr==103)		
				{
				if(mbdat>=10 && mbdat<=1000) lc640_write_int(EE_FZ_ISW12,mbdat);
	     		}
			else if(mbadr==104)		
				{
				if(mbdat>=UB20 && mbdat<=3000) lc640_write_int(EE_FZ_U2,mbdat);
	     		}
			else if(mbadr==105)		
				{
				if(mbdat>=10 && mbdat<=1000) lc640_write_int(EE_FZ_IMAX2,mbdat);
	     		}
			else if(mbadr==106)		
				{
				if(mbdat>=1 && mbdat<=10) lc640_write_int(EE_FZ_T2,mbdat);
	     		}	 
			else if(mbadr==107)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_AV_OFF_AVT,mbdat);
	     		}				
		   	else if(mbadr==108)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_APV_ON1,mbdat);
	     		}
		  	else if(mbadr==109)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_APV_ON2,mbdat);
	     		}		   
		 	else if(mbadr==110)		
				{
				if(mbdat>=1 && mbdat<=24) lc640_write_int(EE_APV_ON2_TIME,mbdat);
	     		}  
			else if(mbadr==111)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_SIGN0,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_SIGN0,0);
	     		} 	   
			else if(mbadr==112)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_ZVUK_EN0,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_ZVUK_EN0,0);
	     		}
			else if(mbadr==113)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_LCD_EN0,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_LCD_EN0,0);
	     		}
			else if(mbadr==114)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_SIGN1,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_SIGN1,0);
	     		} 	   
			else if(mbadr==115)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_ZVUK_EN1,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_ZVUK_EN1,0);
	     		}
			else if(mbadr==116)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_LCD_EN1,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_LCD_EN1,0);
	     		}
			else if(mbadr==117)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_SIGN2,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_SIGN2,0);
	     		} 	   
			else if(mbadr==118)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_ZVUK_EN2,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_ZVUK_EN2,0);
	     		}
			else if(mbadr==119)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_LCD_EN2,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_LCD_EN2,0);
	     		}
			else if(mbadr==120)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_SIGN3,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_SIGN3,0);
	     		} 	   
			else if(mbadr==121)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_ZVUK_EN3,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_ZVUK_EN3,0);
	     		}
			else if(mbadr==122)		
				{
				if(mbdat==0)	   lc640_write_int(EE_SK_LCD_EN3,0xFFFF);
				else if(mbdat==1) lc640_write_int(EE_SK_LCD_EN3,0);
	     		}		  
		   	else if(mbadr==123)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_TERMOKOMP,mbdat);
	     		}
			else if(mbadr==124)		
				{
				if(mbdat<=500) lc640_write_int(EE_FORVARDBPSCHHOUR,mbdat);
	     		}
			else if(mbadr==125)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_DOP_RELE_FUNC,mbdat);
	     		}
			else if(mbadr==126)		
				{
				if(mbdat<=2) lc640_write_int(EE_IPS_BLOCK_SRC,mbdat);
	     		}
			else if(mbadr==127)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_IPS_BLOCK_LOG,mbdat);
	     		} 
		   	else if(mbadr==128)		
				{
				if(mbdat>0 && mbdat<=254) lc640_write_int(EE_MODBUS_ADRESS,mbdat);
	     		}
			else if(mbadr==129)		
				{
/*!!!				if(mbdat==120 || mbdat==240 || mbdat==480 || mbdat==960 || mbdat==1920 
				|| mbdat==3840 || mbdat==5760 || mbdat==11520){ 
					lc640_write_int(EE_MODBUS_BAUDRATE,mbdat);
					MODBUS_BAUDRATE=mbdat;
					sc16is700_init((uint32_t)(MODBUS_BAUDRATE*10UL));
					}*/
	     		} 	
			else if(mbadr==130)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_ETH_IS_ON,mbdat);
	     		}	 
			else if(mbadr==131)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_ETH_DHCP_ON,mbdat);
	     		}
			else if(mbadr==132)  //IP адрес
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_IP_1,mbdat);
	     		}
			else if(mbadr==133)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_IP_2,mbdat);
	     		}
			else if(mbadr==134)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_IP_3,mbdat);
	     		}
			else if(mbadr==135)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_IP_4,mbdat);
	     		}
			else if(mbadr==136)	//маска подсети	
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_MASK_1,mbdat);
	     		}
			else if(mbadr==137)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_MASK_2,mbdat);
	     		}
			else if(mbadr==138)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_MASK_3,mbdat);
	     		}
			else if(mbadr==139)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_MASK_4,mbdat);
	     		}
			else if(mbadr==140)	//шлюз
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_GW_1,mbdat);
	     		}
			else if(mbadr==141)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_GW_2,mbdat);
	     		}
			else if(mbadr==142)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_GW_3,mbdat);
	     		}
			else if(mbadr==143)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_GW_4,mbdat);
	     		}	 
			else if(mbadr==144)		
				{
				lc640_write_int(EE_ETH_SNMP_PORT_READ,mbdat);
	     		}
			else if(mbadr==145)		
				{
				lc640_write_int(EE_ETH_SNMP_PORT_WRITE,mbdat);
	     		}
			else if(mbadr==146)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY,mbdat);
	     		}
			else if(mbadr==147)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY+2,mbdat);
	     		}
			else if(mbadr==148)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY+4,mbdat);
	     		}
			else if(mbadr==149)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY+6,mbdat);
	     		}
			else if(mbadr==150)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY+8,mbdat);
	     		}
			else if(mbadr==151)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY+10,mbdat);
	     		}
			else if(mbadr==152)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY+12,mbdat);
	     		}
			else if(mbadr==153)		
				{
				if(mbdat<=255) lc640_write_int(EE_COMMUNITY+14,mbdat);
	     		}
			else if(mbadr==154)  //TRAP1 IP адрес
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP1_IP_1,mbdat);
	     		}
			else if(mbadr==155)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP1_IP_2,mbdat);
	     		}
			else if(mbadr==156)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP1_IP_3,mbdat);
	     		}
			else if(mbadr==157)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP1_IP_4,mbdat);
	     		}
			else if(mbadr==158)  //TRAP2 IP адрес
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP2_IP_1,mbdat);
	     		}
			else if(mbadr==159)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP2_IP_2,mbdat);
	     		}
			else if(mbadr==160)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP2_IP_3,mbdat);
	     		}
			else if(mbadr==161)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP2_IP_4,mbdat);
	     		}
			else if(mbadr==162)  //TRAP3 IP адрес
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP3_IP_1,mbdat);
	     		}
			else if(mbadr==163)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP3_IP_2,mbdat);
	     		}
			else if(mbadr==164)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP3_IP_3,mbdat);
	     		}
			else if(mbadr==165)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP3_IP_4,mbdat);
	     		}
			else if(mbadr==166)  //TRAP4 IP адрес
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP4_IP_1,mbdat);
	     		}
			else if(mbadr==167)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP4_IP_2,mbdat);
	     		}
			else if(mbadr==168)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP4_IP_3,mbdat);
	     		}
			else if(mbadr==169)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP4_IP_4,mbdat);
	     		}
			else if(mbadr==170)  //TRAP5 IP адрес
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP5_IP_1,mbdat);
	     		}
			else if(mbadr==171)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP5_IP_2,mbdat);
	     		}
			else if(mbadr==172)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP5_IP_3,mbdat);
	     		}
			else if(mbadr==173)		
				{
				if(mbdat<=255) lc640_write_int(EE_ETH_TRAP5_IP_4,mbdat);
	     		}
			else if(mbadr==174)		
				{
				if(mbdat<=255) lc640_write_int(EE_WEB_PASSWORD,mbdat);
	     		}
			else if(mbadr==175)		
				{
				if(mbdat<=255) lc640_write_int(EE_WEB_PASSWORD+2,mbdat);
	     		}
			else if(mbadr==176)		
				{
/*!!!				if(mbdat<=255) lc640_write_int(EE_WEB_PASSWORD+4,mbdat);
	     		}
			else if(mbadr==177 && mbdat>0) bRESET_INT_WDT=1;// перегрузка УКУ, инициализировать интернет    
			else if(mbadr==178)		
				{
				mbdat/=10;
				if(mbdat<=6000) lc640_write_int(EE_TVENTMAX,mbdat);*/
	     		} 
		   	else if(mbadr==179)		
				{
				if(mbdat<=2) lc640_write_int(EE_ICA_EN,mbdat);
	     		}
			else if(mbadr==180)		
				{
				if(mbdat<=2) lc640_write_int(EE_ICA_CH,mbdat);
	     		}
			else if(mbadr==181)  //IP адрес второго ИПС
				{
				if(mbdat<=255) lc640_write_int(EE_ICA_MODBUS_TCP_IP1,mbdat);
	     		}
			else if(mbadr==182)		
				{
				if(mbdat<=255) lc640_write_int(EE_ICA_MODBUS_TCP_IP2,mbdat);
	     		}
			else if(mbadr==183)		
				{
				if(mbdat<=255) lc640_write_int(EE_ICA_MODBUS_TCP_IP3,mbdat);
	     		}
			else if(mbadr==184)		
				{
				if(mbdat<=255) lc640_write_int(EE_ICA_MODBUS_TCP_IP4,mbdat);
	     		}
			else if(mbadr==185)		
				{
				if(mbdat>0 && mbdat<=254) lc640_write_int(EE_ICA_MODBUS_TCP_UNIT_ID,mbdat);
	     		}
			else if(mbadr==186)		
				{
				if(mbdat>0 && mbdat<=254) lc640_write_int(EE_ICA_MODBUS_ADDRESS,mbdat);
	     		}
			else if(mbadr==187)		
				{
				if(mbdat>=10 && mbdat<=100) lc640_write_int(EE_PWM_START,mbdat);
	     		}
			else if(mbadr==188)		
				{
				if(mbdat>=1 && mbdat<=3) lc640_write_int(EE_KB_ALGORITM,mbdat);
	     		}
			else if(mbadr==189)		
				{
				if(mbdat>=1 && mbdat<=5) lc640_write_int(EE_REG_SPEED,mbdat);
	     		}
			else if(mbadr==190)		
				{
				if(mbdat==0 || mbdat==1) lc640_write_int(EE_SMART_SPC,mbdat);
	     		}
			else if(mbadr==191)		
				{
				if(mbdat==1 || mbdat==3) lc640_write_int(EE_NUMPHASE,mbdat);
	     		}
			else if(mbadr==192)		
				{
				if(mbdat>=10 && mbdat<=100) lc640_write_int(EE_TVENTON,mbdat);
	     		}
			else if(mbadr==193)		
				{
				if(mbdat>=10 && mbdat<=100) lc640_write_int(EE_TVENTOFF,mbdat);
	     		}
			else if(mbadr==194)		
				{
				if(mbdat<=2) lc640_write_int(EE_RELEVENTSIGN,mbdat);
	     		}
			else if(mbadr==195)		
				{
				if(mbdat<=2) lc640_write_int(EE_NPN_OUT,mbdat);
	     		}
			else if(mbadr==196)		
				{
				if(mbdat>=100 && mbdat<=2500) lc640_write_int(EE_UONPN,mbdat);
	     		}
			else if(mbadr==197)		
				{
				if(mbdat>=100 && mbdat<=2500) lc640_write_int(EE_UVNPN,mbdat);
	     		}
			else if(mbadr==198)		
				{
				if(mbdat>=10 && mbdat<=60) lc640_write_int(EE_TZNPN,mbdat);
	     		}		
			else if(mbadr==200)		
				{
				if(mbdat==1 ) command_rki=36;
				else if(mbdat==10 ) command_rki=37;
				else if(mbdat==0xFFFF ) command_rki=38; //-1
				else if(mbdat==0xFFF6 ) command_rki=39;
	     		}
			else if(mbadr==201)		
				{
				if(mbdat==1 ) command_rki=40;
				else if(mbdat==10 ) command_rki=41;
				else if(mbdat==0xFFFF ) command_rki=42;
				else if(mbdat==0xFFF6 ) command_rki=43;
	     		}
			else if(mbadr==202)		
				{
				if(mbdat==1 ) command_rki=14;
				else if(mbdat==0xFFFF ) command_rki=13;
	     		}
			else if(mbadr==203)		
				{
				if(mbdat==1 ) command_rki=20;
				else if(mbdat==5 ) command_rki=22;
				else if(mbdat==0xFFFF ) command_rki=19;
				else if(mbdat==0xFFFB ) command_rki=21;
	     		}
			else if(mbadr==204)		
				{
				if(mbdat==1 ) command_rki=24;
				else if(mbdat==5 ) command_rki=26;
				else if(mbdat==0xFFFF ) command_rki=23;
				else if(mbdat==0xFFFB ) command_rki=25;
	     		}
			else if(mbadr==205)		
				{
				if(mbdat==1 ) command_rki=28;
				else if(mbdat==5 ) command_rki=30;
				else if(mbdat==0xFFFF ) command_rki=27;
				else if(mbdat==0xFFFB ) command_rki=29;
	     		}
			else if(mbadr==206)		
				{
				if(mbdat==1 ) command_rki=16;
				else if(mbdat==10 ) command_rki=18;
				else if(mbdat==0xFFFF ) command_rki=15;
				else if(mbdat==0xFFF6 ) command_rki=17;
	     		}

			else if(mbadr==210)		
				{
				lc640_write_int(ADR_EE_BAT_C_NOM[0],mbdat);
				}
			else if(mbadr==211)		
				{
				lc640_write_int(ADR_EE_BAT_C_NOM[1],mbdat);
				}
/*!!!			else if(mbadr==100)		//Передача шима для управления от ведущего ИПС
				{
				if(mbdat&0x4000)
					{
					short tempSSSS;
					tempSSSS=mbdat&0x3fff;
					if((tempSSSS>0)&&(tempSSSS<5))tempSSSS=0;
					else if(tempSSSS>=60)tempSSSS=60;
					if(TBAT!=tempSSSS)lc640_write_int(EE_TBAT,tempSSSS);
					main_kb_cnt=(tempSSSS*60)-20;
					}
				else ica_cntrl_hndl=mbdat;
				ica_cntrl_hndl_cnt=200;
				}
			else if(mbadr==101)		//Значение тока в ведомом ИПСе (прочитанное мастером в ведомом и переданное ведущему)
				{
				ica_your_current=mbdat;
				ica_cntrl_hndl_cnt=200;
				}*/
}
//---------------------------
unsigned char inbuf_ee_wr_rd[20], cnt_inbuf_ee_wr_read, cnt_inbuf_ee_write_rd;
unsigned short adr_ee_wr_rd;

void eeprom_wr_rd (unsigned char arg){
/*!!!	if(cnt_inbuf_ee_write_rd==0 && cnt_inbuf_ee_wr_read==0 && arg=='r'){inbuf_ee_wr_rd[0]=arg; cnt_inbuf_ee_wr_read=1;}
	else if(cnt_inbuf_ee_wr_read==1 && arg=='e'){inbuf_ee_wr_rd[1]=arg; cnt_inbuf_ee_wr_read=2;}
	else if(cnt_inbuf_ee_wr_read==2 && arg=='a'){inbuf_ee_wr_rd[2]=arg; cnt_inbuf_ee_wr_read=3;}
	else if(cnt_inbuf_ee_wr_read==3 && arg=='d'){inbuf_ee_wr_rd[3]=arg; cnt_inbuf_ee_wr_read=4;}
	else if(cnt_inbuf_ee_wr_read==4)			{inbuf_ee_wr_rd[4]=arg; cnt_inbuf_ee_wr_read=5;}
	else if(cnt_inbuf_ee_wr_read==5)   			{inbuf_ee_wr_rd[5]=arg; cnt_inbuf_ee_wr_read=6;} 
	else if(cnt_inbuf_ee_wr_read==6 && arg==crc_87(inbuf_ee_wr_rd,6)){cnt_inbuf_ee_wr_read=7; inbuf_ee_wr_rd[6]=arg;}
	else if(cnt_inbuf_ee_wr_read==7 && arg==crc_95(inbuf_ee_wr_rd,6)){cnt_inbuf_ee_wr_read=8; inbuf_ee_wr_rd[7]=arg;}
	else if(cnt_inbuf_ee_wr_read==8 && arg==8)	{inbuf_ee_wr_rd[8]=arg; cnt_inbuf_ee_wr_read=9;}
	else if(cnt_inbuf_ee_wr_read==9 ){
		unsigned char i;
		inbuf_ee_wr_rd[9]=0;
	 	for (i=0;i<9;i++){inbuf_ee_wr_rd[9]^=inbuf_ee_wr_rd[i];}
		if(arg==inbuf_ee_wr_rd[9]) cnt_inbuf_ee_wr_read=10;
		else cnt_inbuf_ee_wr_read=0;
	}
	else if(cnt_inbuf_ee_wr_read==10 && arg==0x0A){
							unsigned short ptr;
							unsigned long data1,data2;
							char temp_out[20],i;
							ptr=inbuf_ee_wr_rd[5];
							ptr=(ptr<<8)+inbuf_ee_wr_rd[4];
							data1=lc640_read_long(ptr);
							data2=lc640_read_long(ptr+4);
							temp_out[17]=0;
							temp_out[0]='r';
							temp_out[1]='e';
							temp_out[2]='a';
							temp_out[3]='d';
							temp_out[4]=*((char*)&ptr);
							temp_out[5]=*(((char*)&ptr)+1);	
							temp_out[6]=*((char*)&data1);
							temp_out[7]=*(((char*)&data1)+1);		
							temp_out[8]=*(((char*)&data1)+2);	
							temp_out[9]=*(((char*)&data1)+3);		
							temp_out[10]=*((char*)&data2);
							temp_out[11]=*(((char*)&data2)+1);		
							temp_out[12]=*(((char*)&data2)+2);	
							temp_out[13]=*(((char*)&data2)+3);	
							temp_out[14]=crc_87(temp_out,14);	
							temp_out[15]=crc_95(temp_out,14);
							temp_out[16]=16;
							for (i=0;i<17;i++)	temp_out[17]^=temp_out[i];
							temp_out[18]=0x0a;
							sc16is700RecieveDisableFlag=1; //запретить прием во время отправки
							sc16is700_wr_buff_ptr(CS16IS7xx_THR, temp_out, 19);//отправить 
							cnt_inbuf_ee_wr_read=0;
	} 
	else cnt_inbuf_ee_wr_read=0;

	if(cnt_inbuf_ee_write_rd==0 && cnt_inbuf_ee_wr_read==0 && arg=='w'){inbuf_ee_wr_rd[0]=arg; cnt_inbuf_ee_write_rd=1;}
	else if(cnt_inbuf_ee_write_rd==1 && arg=='r'){inbuf_ee_wr_rd[1]=arg; cnt_inbuf_ee_write_rd=2;}
	else if(cnt_inbuf_ee_write_rd==2 && arg=='i'){inbuf_ee_wr_rd[2]=arg; cnt_inbuf_ee_write_rd=3;}
	else if(cnt_inbuf_ee_write_rd==3 && arg=='t'){inbuf_ee_wr_rd[3]=arg; cnt_inbuf_ee_write_rd=4;}
	else if(cnt_inbuf_ee_write_rd==4 && arg=='e'){inbuf_ee_wr_rd[4]=arg; cnt_inbuf_ee_write_rd=5;}
   	else if(cnt_inbuf_ee_write_rd>=5 && cnt_inbuf_ee_write_rd<=16){inbuf_ee_wr_rd[cnt_inbuf_ee_write_rd]=arg; ++cnt_inbuf_ee_write_rd;}
	else if(cnt_inbuf_ee_write_rd==17 && arg==17){inbuf_ee_wr_rd[17]=arg; cnt_inbuf_ee_write_rd=18;}
	else if(cnt_inbuf_ee_write_rd==18){inbuf_ee_wr_rd[18]=arg; cnt_inbuf_ee_write_rd=19;}
	else if(cnt_inbuf_ee_write_rd==19 && arg==0x0A){
		if(inbuf_ee_wr_rd[15]==crc_87(inbuf_ee_wr_rd,15) && inbuf_ee_wr_rd[16]==crc_95(inbuf_ee_wr_rd,15)){
							unsigned short ptr;
							unsigned long data1,data2;
							char temp_out[20],i;
							ptr=inbuf_ee_wr_rd[6];
							ptr=(ptr<<8)+inbuf_ee_wr_rd[5];
							*((char*)&data1)=inbuf_ee_wr_rd[7];
							*(((char*)&data1)+1)=inbuf_ee_wr_rd[8];
							*(((char*)&data1)+2)=inbuf_ee_wr_rd[9];
							*(((char*)&data1)+3)=inbuf_ee_wr_rd[10];
							*((char*)&data2)=inbuf_ee_wr_rd[11];
							*(((char*)&data2)+1)=inbuf_ee_wr_rd[12];
							*(((char*)&data2)+2)=inbuf_ee_wr_rd[13];
							*(((char*)&data2)+3)=inbuf_ee_wr_rd[14];	
							lc640_write_long(ptr,data1);
							lc640_write_long(ptr+4,data2);
							temp_out[10]=0;
							temp_out[0]='w';
							temp_out[1]='r';
							temp_out[2]='i';
							temp_out[3]='t';
							temp_out[4]='e';
							temp_out[5]=*((char*)&ptr);
							temp_out[6]=*(((char*)&ptr)+1);	
							temp_out[7]=crc_87(temp_out,7);	
							temp_out[8]=crc_95(temp_out,7);			
							temp_out[9]=9;							
							for (i=0;i<10;i++)temp_out[10]^=temp_out[i];
							temp_out[11]=0x0a;
							sc16is700RecieveDisableFlag=1; //запретить прием во время отправки
							sc16is700_wr_buff_ptr(CS16IS7xx_THR, temp_out, 12);//отправить
		
		}		
		cnt_inbuf_ee_write_rd=0;
	}
	else cnt_inbuf_ee_write_rd=0;*/

}





