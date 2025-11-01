
#include "global_include.h"


//#include "mess.h"

unsigned short max_net_slot;
signed short cnt_net_drv;
unsigned char bINTERN_BUS_CAN_STOP;		//Активность на внутренней шине CAN остановлена
unsigned char bINTERN_BUS_CAN_IN;		//Есть пришедшие сообщения по внутренней шине CAN
unsigned char intern_bus_can_rxbuff[10];	//Приемный буфер внутренней шины кан

//-----------------------------------------------
//отладка
short inter_bus_can_plazma;

//-----------------------------------------------
//Опрос внутренней шины CAN
void intern_bus_can_hndl(void)
{
//inter_bus_can_plazma++;
max_net_slot=NUMIST;
if(++cnt_net_drv>max_net_slot) 
	{
	cnt_net_drv=-11;
	} 


if((cnt_net_drv>=0)&&(cnt_net_drv<=NUMIST)) // с 1 по 12 посылки адресные
	{
	if(mess_find_unvol(MESS2NET_DRV))
		{
		if(mess_data[0]==PARAM_BPS_NET_OFF)
			{
			//mess_data[1]=1;
			if(sub_ind1==cnt_net_drv)
				{
				return;
				}
			}
		}
			   
	if(!bINTERN_BUS_CAN_STOP)
		{
		if(avar_bps_reset_cnt || bps[cnt_net_drv]._apv_reset_av_timer)  intern_bus_can_transmit(cnt_net_drv,cnt_net_drv,CMND,ALRM_RES,0,0,0,0);
		else intern_bus_can_transmit(cnt_net_drv,cnt_net_drv,GETTM,bps[cnt_net_drv]._flags_tu,*((char*)(&bps[cnt_net_drv]._vol_u)),*((char*)((&bps[cnt_net_drv]._vol_u))+1),*((char*)(&bps[cnt_net_drv]._vol_i)),*((char*)((&bps[cnt_net_drv]._vol_i))+1));
		}
	if(cnt_net_drv<NUMIST)
		{
		if(bps[cnt_net_drv]._cnt<CNT_SRC_MAX)
			{    
			bps[cnt_net_drv]._cnt++;
			if( (bps[cnt_net_drv]._cnt>=CNT_SRC_MAX) && (!net_av) && (!(bps[cnt_net_drv]._av&0x08)) && (cnt_net_drv<NUMIST) ) 
				{
				avar_bps_hndl(cnt_net_drv,3,1);
				}
			}
		else bps[cnt_net_drv]._cnt=CNT_SRC_MAX;
					
		if((bps[cnt_net_drv]._cnt>=3)&&(bps[cnt_net_drv]._cnt_old<3))bps[cnt_net_drv]._cnt_more2++;
		bps[cnt_net_drv]._cnt_old=bps[cnt_net_drv]._cnt;
		}
	}

else if(cnt_net_drv==-4)
	{
    if(!bINTERN_BUS_CAN_STOP)intern_bus_can_transmit(GETTM_IBATMETER,GETTM_IBATMETER,0,0,0,0,0,0);
    if(ibat_metr_cnt[0]<60)ibat_metr_cnt[0]+=3;
	}

else if(bdr_zapros==1 && cnt_net_drv==-1 )  //o_15
//else if(cnt_net_drv==-1)
	{
    if(!bINTERN_BUS_CAN_STOP)intern_bus_can_transmit(PUT_BDR,PUT_BDR,bdr_transmit_stat,bdr_transmit_stat,*((char*)((&UMAX))+1),*((char*)(&DU)),*((char*)((&DU))+1),0);
    //plazma_pavlik++;
	bdr_zapros=0;//o_15
	}


//oleg_start
else if( net_in_zapros && cnt_net_drv==-3) // запрос для сетевого ввода  //o_15
	{
     if(!bINTERN_BUS_CAN_STOP)
		{
		if(net_in_zapros==2) net_in_zapros=1; //o_15
		else net_in_zapros=0; //o_15
		intern_bus_can_transmit(0xE6,0xE6,count_mess_net_in,command_net_in,0,0,0,0);
		command_net_in=0;
		++count_mess_net_in;
		if(count_mess_net_in>5) count_mess_net_in=0;
		if(no_net_in<NO_NET_IN) ++no_net_in;
		else {
			net_in_u1_a=0;
			net_in_u1_b=0;
			net_in_u1_c=0;
			net_in_i1_a=0;
			net_in_i1_b=0;
			net_in_i1_c=0;
			net_in_p1_a=0;
			net_in_p1_b=0;
			net_in_p1_c=0;
			net_in_s1_a=0;
			net_in_s1_b=0;
			net_in_s1_c=0;
			net_in_f1=0; 
			net_in_u2_a=0;
			net_in_u2_b=0;
			net_in_u2_c=0;
			net_in_i2_a=0;
			net_in_i2_b=0;
			net_in_i2_c=0;
			net_in_p2_a=0;
			net_in_p2_b=0;
			net_in_p2_c=0;
			net_in_s2_a=0;
			net_in_s2_b=0;
			net_in_s2_c=0;
			net_in_f2=0;
			priority_net_in=0;
			u_min_net_in=0; 
			u_max_net_in=0; 
			i_min_net_in=0;
			hysteresis_net_in=0;
			t_inclusion_net_in=0;
			t_shutdown_net_in=0;
		}
		}
     }
else if( num_rki && cnt_net_drv==-2 && rki_zapros) // запрос для РКИ	//rki_1_s	//o_14	 //o_15
	{
     if(!bINTERN_BUS_CAN_STOP)
		{		
		intern_bus_can_transmit(0xE7,0xE7,count_mess_rki,command_rki,0,0,0,0);
		if(rki_zapros==2) {rki_zapros=1;}	 //o_15
		else rki_zapros=0; //o_14   		 //o_15
		command_rki=0;
		++count_mess_rki;
		if( (type_rki==1 && count_mess_rki>6) || (type_rki==0 && count_mess_rki>1) ) count_mess_rki=0;	
		if(no_rki<NO_RKI) ++no_rki;
		else{
			char v,z;
			r_iz_plus=0;
			r_iz_minus=0;
			r_iz_porog_pred=0;
			r_iz_porog_error=0;
			v_plus=0;
			v_minus=0;
			u_asymmetry=0;  	//o_3
			Ubus=0;				//o_3
			for(v=0;v<24;v++){	sk_alarm_table[v]=0; sk1_24_table[v]=0;	} //o_3
			asymmetry=0;
			Iddt_porog_pred=0;
			Iddt_porog_error=0;
			asymmetry_porog=0;
			u_asymmetry_porog_up=0;
			u_asymmetry_porog=0;
			u_asymmetry_porog_down=0;
			porog_u_in=0;
			for(v=0;v<8;v++) { 
				for(z=0;z<6;z++) Rddt[v][z]=0;
			}
			status_izm_r=0;
			sk_alarm=0;
			n_error_ddt_uku=0;
			count_Iddt=0;
			ddt_error=0;
			}
		}
     }
//rki_1_e
		





else if(cnt_net_drv==-5)
	{
	if(!bINTERN_BUS_CAN_STOP)intern_bus_can_transmit(0xff,0xff,MEM_KF,*((char*)(&UMAX)),*((char*)((&UMAX))+1),*((char*)(&DU)),*((char*)((&DU))+1),0);
	} 
     
else if(cnt_net_drv==-6)
	{
	if(!bINTERN_BUS_CAN_STOP)intern_bus_can_transmit(0xff,0xff,MEM_KF1,*((char*)(&TMAX)),*((char*)((&TMAX))+1),*((char*)(&TSIGN)),*((char*)((&TSIGN))+1),(char)TZAS);
	} 
else if(cnt_net_drv==-7)
	{                 
	static char makb_cnt;
	makb_cnt++;
	if(makb_cnt>=4)makb_cnt=0;
    if(!bINTERN_BUS_CAN_STOP)intern_bus_can_transmit(14,14,GET_MAKB,makb_cnt,makb_cnt,0,0,0);
	makb[makb_cnt]._cnt++;
	if(makb[makb_cnt]._cnt>20)makb[makb_cnt]._cnt=20;
	}
	
	
else if(cnt_net_drv==-8)
	{
	if(!bINTERN_BUS_CAN_STOP)intern_bus_can_transmit(0xff,0xff,MEM_KF1,*((char*)(&TMAX)),*((char*)((&TMAX))+1),*((char*)(&TSIGN)),*((char*)((&TSIGN))+1),(char)TZAS);
	}

else if(cnt_net_drv==-9)
	{
	if(!bINTERN_BUS_CAN_STOP)
		{
/*		intern_bus_can_transmit(cnt_net_drv,cnt_net_drv,GETTM,zTTBatteryHndlCmnd,zTTBatteryHndlCmnd,TELECORE2017_EXT_VENT_PWM,TELECORE2017_INT_VENT_PWM,0);
		zTTBatteryHndlCmnd=0;
		lakb[0]._cnt++;
		if(lakb[0]._cnt>20)lakb[0]._cnt=20;
		//lakb[1]._cnt++;
		//if(lakb[1]._cnt>20)lakb[1]._cnt=20;
		if(li_bat._canErrorCnt<20)li_bat._canErrorCnt++;
		else li_bat._canError=1;*/
		}
	}

else if( lvbd_zapros && cnt_net_drv==-10) // запрос для LVBD	 //o_15
	{
     if(!bINTERN_BUS_CAN_STOP)
		{
		unsigned char ips_stat=0;
//Структура переменных	avar_stat
//1бит  - питающая сеть
//2бита - батареи
//12бит - БПСы
//5бит  - инверторы
//4бита - внешние датчики температуры
//4бита - внешние сухие контакты
//NUMIST -количество БПС
		if(lvbd_zapros==2){lvbd_zapros=1;}//o_15
		else lvbd_zapros=0; //o_15
		if((kb_full_ver)||(kb_cnt_2lev)||(kb_cnt_1lev)) ips_stat|=0x01; //если идет контроль АКБ
		else ips_stat&=0xFE;
		if(avar_stat&0x01) ips_stat|=0x02; //если есть авария сети
		else ips_stat&=0xFD;
		intern_bus_can_transmit(PUT_LVBD,PUT_LVBD,count_mess_lvbd,command_lvbd,ips_stat,(char)(data_lvbd>>8),(char)data_lvbd,0);
		command_lvbd=0;
		++count_mess_lvbd;
		if(count_mess_lvbd>3) count_mess_lvbd=0;	
		if(no_lvbd<NO_LVBD) ++no_lvbd;
		else{ //обнулить
			 LVBD_adress_rs485=0;
			 LVBD_mode_rele_enable=0;
			 LVBD_num_meas=0;
			 LVBD_speed_rs485=0;
			 LVBD_porog_U1=0;
			 LVBD_porog_U2=0;
			 LVBD_Uload_rele_en=0;
			 LVBD_Uakb_rele_en=0;
			 ver_soft_lvbd=0;
			 lvbd_Uload=0;
			 lvbd_Uakb=0;
			 LVBD_status=0;
			}
		}
     }

else if(cnt_net_drv==-11)
	{
    if(!bINTERN_BUS_CAN_STOP)intern_bus_can_transmit(GETTM_IBATMETER2,GETTM_IBATMETER2,0,0,0,0,0,0);
    if(ibat_metr_cnt[1]<60)ibat_metr_cnt[1]+=3;
	}

}
	

//-----------------------------------------------
void intern_bus_can_in_an(void)
{
char i;
//signed short temp_SS;
char slave_num;
	
if(!bINTERN_BUS_CAN_IN) return;
	
bINTERN_BUS_CAN_IN=0;

	inter_bus_can_plazma++;
	
if (intern_bus_can_rxbuff[0]==PUT_LVBD) {
	no_lvbd=0;
	if(intern_bus_can_rxbuff[1]==0) {
	  	lvbd_Uload=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		lvbd_Uakb=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		LVBD_status=intern_bus_can_rxbuff[6];
		LVBD_num_meas=intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==1) {
	  	LVBD_porog_U1=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		LVBD_porog_U2=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		LVBD_Uload_rele_en=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==2) {
	  	LVBD_speed_rs485=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		LVBD_adress_rs485=intern_bus_can_rxbuff[4];
		LVBD_mode_rele_enable=intern_bus_can_rxbuff[5];
		ver_soft_lvbd=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==3) {
		LVBD_Uakb_rele_en=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
	}
}

// oleg_start
//rki_1_s
if (intern_bus_can_rxbuff[0]==0xE7) { 
	no_rki=0;
	if(intern_bus_can_rxbuff[1]==0) { type_rki=1;
		r_iz_plus=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		r_iz_minus=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		r_iz_porog_pred=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==1) {
		r_iz_porog_error=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		v_plus=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		v_minus=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
		if(v_plus>v_minus) u_asymmetry=v_plus-v_minus; //o_3
		else u_asymmetry=v_minus-v_plus;			   //o_3
		Ubus=v_minus+v_plus;			   				//o_3
	} 
	else if(intern_bus_can_rxbuff[1]==2) {
		asymmetry=intern_bus_can_rxbuff[2];
		sk1_24=intern_bus_can_rxbuff[3];
		sk1_24=sk1_24<<16;
		sk1_24=sk1_24+((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		count_Iddt=intern_bus_can_rxbuff[6];
		ddt_error=intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==3) {
		Iddt_porog_pred=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		Iddt_porog_error=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		n_error_ddt_uku=intern_bus_can_rxbuff[6];
		u_rki=intern_bus_can_rxbuff[7];
		//o_3_s
		for(i=0;i<24;i++){
			if(sk1_24 & 0x01UL<<i) sk1_24_table[i]=1;
			else sk1_24_table[i]=0;
		}
		for(i=0;i<8;i++){
			if(ddt_error & 0x01UL<<i) ddt_error_table[i]=1;
			else ddt_error_table[i]=0;
		}
		//o_3_e
	}
	else if(intern_bus_can_rxbuff[1]==4) {
		Rddt[0][0]=intern_bus_can_rxbuff[2];
		Rddt[0][1]=intern_bus_can_rxbuff[3];
		Rddt[0][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[0][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==5) {
		Rddt[1][0]=intern_bus_can_rxbuff[2];
		Rddt[1][1]=intern_bus_can_rxbuff[3];
		Rddt[1][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[1][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==6) {
		Rddt[2][0]=intern_bus_can_rxbuff[2];
		Rddt[2][1]=intern_bus_can_rxbuff[3];
		Rddt[2][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[2][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==7) {
		Rddt[3][0]=intern_bus_can_rxbuff[2];
		Rddt[3][1]=intern_bus_can_rxbuff[3];
		Rddt[3][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[3][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==8) {
		Rddt[4][0]=intern_bus_can_rxbuff[2];
		Rddt[4][1]=intern_bus_can_rxbuff[3];
		Rddt[4][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[4][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==9) {
		Rddt[5][0]=intern_bus_can_rxbuff[2];
		Rddt[5][1]=intern_bus_can_rxbuff[3];
		Rddt[5][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[5][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==10) {
		Rddt[6][0]=intern_bus_can_rxbuff[2];
		Rddt[6][1]=intern_bus_can_rxbuff[3];
		Rddt[6][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[6][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==11) {
		Rddt[7][0]=intern_bus_can_rxbuff[2];
		Rddt[7][1]=intern_bus_can_rxbuff[3];
		Rddt[7][2]=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		Rddt[7][3]=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==12) {
		status_izm_r=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		sk_alarm=((unsigned int)intern_bus_can_rxbuff[4]<<16)+((unsigned int)intern_bus_can_rxbuff[5]<<8) + intern_bus_can_rxbuff[6];

		//o_3_s
		for(i=0;i<24;i++){
			if(sk_alarm & 0x01UL<<i) sk_alarm_table[i]=1;
			else sk_alarm_table[i]=0;
		}
		//o_3_e	 
		asymmetry_porog=intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==13) {
		porog_u_in=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		u_asymmetry_porog_up=intern_bus_can_rxbuff[4];
		u_asymmetry_porog=intern_bus_can_rxbuff[5];
		u_asymmetry_porog_down=intern_bus_can_rxbuff[6];
		ver_soft=intern_bus_can_rxbuff[7];
	}
	
	//***************************
	else if(intern_bus_can_rxbuff[1]==200) { type_rki=0;
		r_iz_plus=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		r_iz_minus=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		r_iz_porog_pred=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==201) {
		r_iz_porog_error=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		v_plus=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		v_minus=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
		if(v_plus>v_minus) u_asymmetry=v_plus-v_minus; //o_3
		else u_asymmetry=v_minus-v_plus;			   //o_3
		Ubus=v_minus+v_plus;			   				//o_3
	}
	else if(intern_bus_can_rxbuff[1]==202) {
		asymmetry=intern_bus_can_rxbuff[2];
		porog_u_in=((unsigned short)intern_bus_can_rxbuff[3]<<8)+intern_bus_can_rxbuff[4];
		asymmetry_porog=intern_bus_can_rxbuff[5];
		status_izm_r=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==203) {
		u_asymmetry_porog_up=intern_bus_can_rxbuff[2];
		u_asymmetry_porog=intern_bus_can_rxbuff[3];
		u_asymmetry_porog_down=intern_bus_can_rxbuff[4];
		ver_soft=intern_bus_can_rxbuff[5];
		u_rki=intern_bus_can_rxbuff[6];
	}
	
	
//status_izm_r=0x3f;
//sk_alarm=0xFFffff;
//status_di1=0xFFffff;
//status_di2=0xFFffff;	
}  //rki_1_e
else if (intern_bus_can_rxbuff[0]==0xE6) {	  // прием от сетевых входов
	no_net_in=0;
	if(intern_bus_can_rxbuff[1]==0) {
		net_in_u1_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_u1_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_u1_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==1) {
		net_in_i1_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_i1_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_i1_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	} 
	else if(intern_bus_can_rxbuff[1]==2) {
		net_in_p1_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_p1_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_p1_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==3) {
	   	net_in_s1_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_s1_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_s1_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==4) {
		net_in_u2_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_u2_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_u2_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==5) {
		net_in_i2_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_i2_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_i2_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	} 
	else if(intern_bus_can_rxbuff[1]==6) {
		net_in_p2_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_p2_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_p2_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==7) {
	   	net_in_s2_a=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_s2_b=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		net_in_s2_c=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==8) {
		net_in_f1=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		net_in_f2=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		priority_net_in=intern_bus_can_rxbuff[6];
		hysteresis_net_in=intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==9) {
		u_min_net_in=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		u_max_net_in=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		i_min_net_in=((unsigned short)intern_bus_can_rxbuff[6]<<8)+intern_bus_can_rxbuff[7];
	}
	else if(intern_bus_can_rxbuff[1]==10) {
		t_inclusion_net_in=((unsigned short)intern_bus_can_rxbuff[2]<<8)+intern_bus_can_rxbuff[3];
		t_shutdown_net_in=((unsigned short)intern_bus_can_rxbuff[4]<<8)+intern_bus_can_rxbuff[5];
		
	}

	
}
// oleg_end

if((((intern_bus_can_rxbuff[0]==sub_ind1)&&(ind==iK_bps))||((intern_bus_can_rxbuff[0]==uavt_bps_pntr)&&(uavt_set_stat==uassSTEP3)))&&(intern_bus_can_rxbuff[1]==PUTID)&&(intern_bus_can_rxbuff[2]==0xdd)&&(intern_bus_can_rxbuff[3]==0xdd)/*&&(sub_ind==6)*/)
	{
	mess_send(MESS2IND_HNDL,PARAM_U_AVT_GOOD,0,10);
	can_reset_cnt=0;
	}


if((intern_bus_can_rxbuff[1]==PUTTM1)&&((intern_bus_can_rxbuff[0]&0x1f)>=0)&&((intern_bus_can_rxbuff[0]&0x1f)<32))
     {
	//can_debug_plazma[1][2]++;
	can_rx_plazma++;
     slave_num=intern_bus_can_rxbuff[0]&0x1f;
     
    if((intern_bus_can_rxbuff[0]&0xe0)==0)bps[slave_num]._device=dSRC;
    else if((intern_bus_can_rxbuff[0]&0xe0)==0x40)bps[slave_num]._device=dINV;
     	
	bps[slave_num]._buff[0]=intern_bus_can_rxbuff[2]; 
	bps[slave_num]._buff[1]=intern_bus_can_rxbuff[3];
	bps[slave_num]._buff[2]=intern_bus_can_rxbuff[4];
	bps[slave_num]._buff[3]=intern_bus_can_rxbuff[5];
	bps[slave_num]._buff[4]=intern_bus_can_rxbuff[6];
	bps[slave_num]._buff[5]=intern_bus_can_rxbuff[7];


/*	can_slot[slave_num,0]=intern_bus_can_rxbuff[0];
	can_slot[slave_num,1]=intern_bus_can_rxbuff[1];
	can_slot[slave_num,2]=intern_bus_can_rxbuff[2];
	can_slot[slave_num,3]=intern_bus_can_rxbuff[3];
	can_slot[slave_num,4]=intern_bus_can_rxbuff[4];
	can_slot[slave_num,5]=intern_bus_can_rxbuff[5];
	can_slot[slave_num,6]=intern_bus_can_rxbuff[6];
	can_slot[slave_num,7]=intern_bus_can_rxbuff[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10;
	
 	if((bps[slave_num]._cnt==0)&&(bps[slave_num]._av&(1<<3))) avar_bps_hndl(slave_num,3,0);

	can_reset_cnt=0;
     }

if((intern_bus_can_rxbuff[1]==PUTTM2)&&((intern_bus_can_rxbuff[0]&0x1f)>=0)&&((intern_bus_can_rxbuff[0]&0x1f)<32))
 	{
     slave_num=intern_bus_can_rxbuff[0]&0x1f;  

    if((intern_bus_can_rxbuff[0]&0xe0)==0)bps[slave_num]._device=dSRC;
    else if((intern_bus_can_rxbuff[0]&0xe0)==0x40)bps[slave_num]._device=dINV;
     
	bps[slave_num]._buff[6]=intern_bus_can_rxbuff[2]; 
	bps[slave_num]._buff[7]=intern_bus_can_rxbuff[3];
	bps[slave_num]._buff[8]=intern_bus_can_rxbuff[4];
	bps[slave_num]._buff[9]=intern_bus_can_rxbuff[5];
	bps[slave_num]._buff[10]=intern_bus_can_rxbuff[6];
	bps[slave_num]._buff[11]=intern_bus_can_rxbuff[7];	


/*	can_slot[slave_num,8]=intern_bus_can_rxbuff[0];
	can_slot[slave_num,9]=intern_bus_can_rxbuff[1];
	can_slot[slave_num,10]=intern_bus_can_rxbuff[2];
	can_slot[slave_num,11]=intern_bus_can_rxbuff[3];
	can_slot[slave_num,12]=intern_bus_can_rxbuff[4];
	can_slot[slave_num,13]=intern_bus_can_rxbuff[5];
	can_slot[slave_num,14]=intern_bus_can_rxbuff[6];
	can_slot[slave_num,15]=intern_bus_can_rxbuff[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
   	}


if((intern_bus_can_rxbuff[1]==PUTTM_IBATMETER)&&((intern_bus_can_rxbuff[0]&0x1f)>=0)&&((intern_bus_can_rxbuff[0]&0x1f)<12))
 	{
    slave_num=intern_bus_can_rxbuff[0]&0x1f;  

    bps[slave_num]._device=dIBAT_METR;
         
	bps[slave_num]._buff[0]=intern_bus_can_rxbuff[2]; 
	bps[slave_num]._buff[1]=intern_bus_can_rxbuff[3];
	bps[slave_num]._buff[2]=intern_bus_can_rxbuff[4];
	bps[slave_num]._buff[3]=intern_bus_can_rxbuff[5];
	bps[slave_num]._buff[4]=intern_bus_can_rxbuff[6];
	bps[slave_num]._buff[5]=intern_bus_can_rxbuff[7];	


/*	can_slot[slave_num,8]=intern_bus_can_rxbuff[0];
	can_slot[slave_num,9]=intern_bus_can_rxbuff[1];
	can_slot[slave_num,10]=intern_bus_can_rxbuff[2];
	can_slot[slave_num,11]=intern_bus_can_rxbuff[3];
	can_slot[slave_num,12]=intern_bus_can_rxbuff[4];
	can_slot[slave_num,13]=intern_bus_can_rxbuff[5];
	can_slot[slave_num,14]=intern_bus_can_rxbuff[6];
	can_slot[slave_num,15]=intern_bus_can_rxbuff[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
	ibat_metr_cnt[0]=0;
   	}

if((intern_bus_can_rxbuff[1]==PUTTM_IBATMETER)&&(intern_bus_can_rxbuff[0]==PUTTM_IBATMETER))
 	{
	ibat_metr_buff_[0][0]=((signed long)intern_bus_can_rxbuff[2])+(((signed long)intern_bus_can_rxbuff[3])<<8);
	ibat_metr_buff_[0][1]=((signed long)intern_bus_can_rxbuff[4])+(((signed long)intern_bus_can_rxbuff[5])<<8);
	bIBAT_SMKLBR[0]=((signed short)intern_bus_can_rxbuff[6])+(((signed short)intern_bus_can_rxbuff[7])<<8);
	if(bIBAT_SMKLBR[0]) bIBAT_SMKLBR_cnt[0]=50;
	if(!bIBAT_SMKLBR[0])
		{
		signed long temp_SL;
		temp_SL=(signed long)ibat_metr_buff_[0][0];
		temp_SL-=(signed long)ibat_metr_buff_[0][1];
		temp_SL*=(signed long)Kibat1[0];
		if((AUSW_MAIN==22010)||(AUSW_MAIN==22011)||(AUSW_MAIN==22035)||(AUSW_MAIN==22033)||(AUSW_MAIN==22063)||(AUSW_MAIN==22023)||(AUSW_MAIN==22043)||(AUSW_MAIN==22044))temp_SL/=2000L;
	
		Ib_ips_termokompensat[0] =(signed short)temp_SL;
		if(bIBAT_SMKLBR_cnt[0])
			{
			bIBAT_SMKLBR_cnt[0]--;
			Ib_ips_termokompensat[0]=Ib_ips_termokompensat_temp[0];
			}
		else 
			{
			Ib_ips_termokompensat_temp[0]=Ib_ips_termokompensat[0];
			}
		}
	ibat_metr_cnt[0]=0;
   	}

if((intern_bus_can_rxbuff[1]==PUTTM_IBATMETER2)&&(intern_bus_can_rxbuff[0]==PUTTM_IBATMETER2))
 	{
	ibat_metr_buff_[1][0]=((signed long)intern_bus_can_rxbuff[2])+(((signed long)intern_bus_can_rxbuff[3])<<8);
	ibat_metr_buff_[1][1]=((signed long)intern_bus_can_rxbuff[4])+(((signed long)intern_bus_can_rxbuff[5])<<8);
	bIBAT_SMKLBR[1]=((signed short)intern_bus_can_rxbuff[6])+(((signed short)intern_bus_can_rxbuff[7])<<8);
	if(bIBAT_SMKLBR[1]) bIBAT_SMKLBR_cnt[1]=50;
	if(!bIBAT_SMKLBR[1])
		{
		signed long temp_SL;
		temp_SL=(signed long)ibat_metr_buff_[1][0];
		temp_SL-=(signed long)ibat_metr_buff_[1][1];
		temp_SL*=(signed long)Kibat1[1];
		if((AUSW_MAIN==22010)||(AUSW_MAIN==22011)||(AUSW_MAIN==22035)||(AUSW_MAIN==22033)||(AUSW_MAIN==22063)||(AUSW_MAIN==22023)||(AUSW_MAIN==22043)||(AUSW_MAIN==22044))temp_SL/=2000L;
	
		Ib_ips_termokompensat[1] =(signed short)temp_SL;
		if(bIBAT_SMKLBR_cnt[1])
			{
			bIBAT_SMKLBR_cnt[1]--;
			Ib_ips_termokompensat[1]=Ib_ips_termokompensat_temp[1];
			}
		else 
			{
			Ib_ips_termokompensat_temp[1]=Ib_ips_termokompensat[1];
			}
		}
	ibat_metr_cnt[1]=0;
   	}

if((intern_bus_can_rxbuff[1]==PUTTM_NET)&&((intern_bus_can_rxbuff[0]&0x1f)>=0)&&((intern_bus_can_rxbuff[0]&0x1f)<12))
 	{
    slave_num=intern_bus_can_rxbuff[0]&0x1f;  

    bps[slave_num]._device=dNET_METR;
         
	bps[slave_num]._buff[0]=intern_bus_can_rxbuff[2]; 
	bps[slave_num]._buff[1]=intern_bus_can_rxbuff[3];
	bps[slave_num]._buff[2]=intern_bus_can_rxbuff[4];
	bps[slave_num]._buff[3]=intern_bus_can_rxbuff[5];
	bps[slave_num]._buff[4]=intern_bus_can_rxbuff[6];
	bps[slave_num]._buff[5]=intern_bus_can_rxbuff[7];	


/*	can_slot[slave_num,8]=intern_bus_can_rxbuff[0];
	can_slot[slave_num,9]=intern_bus_can_rxbuff[1];
	can_slot[slave_num,10]=intern_bus_can_rxbuff[2];
	can_slot[slave_num,11]=intern_bus_can_rxbuff[3];
	can_slot[slave_num,12]=intern_bus_can_rxbuff[4];
	can_slot[slave_num,13]=intern_bus_can_rxbuff[5];
	can_slot[slave_num,14]=intern_bus_can_rxbuff[6];
	can_slot[slave_num,15]=intern_bus_can_rxbuff[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
   	}


if((intern_bus_can_rxbuff[1]==PUTTM_NET1)&&((intern_bus_can_rxbuff[0]&0x1f)>=0)&&((intern_bus_can_rxbuff[0]&0x1f)<12))
 	{
    slave_num=intern_bus_can_rxbuff[0]&0x1f;  

    bps[slave_num]._device=dNET_METR;
         
	bps[slave_num]._buff[6]=intern_bus_can_rxbuff[2]; 
	bps[slave_num]._buff[7]=intern_bus_can_rxbuff[3];
	
	//net_F= intern_bus_can_rxbuff[2]+ (intern_bus_can_rxbuff[3]*256);

	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
   	}

if( (intern_bus_can_rxbuff[0]==MEM_KF)&&(intern_bus_can_rxbuff[1]==1)&&(intern_bus_can_rxbuff[2]==1))
     {
     power_summary_tempo=*((signed short*)&intern_bus_can_rxbuff[3]);
     power_current_tempo=*((signed short*)&intern_bus_can_rxbuff[5]);
	//ext_can_cnt++;
	can_reset_cnt=0;
     }


if( ((intern_bus_can_rxbuff[0]&0x1f)==8)&&((intern_bus_can_rxbuff[1])==PUTTM) )
     {
     adc_buff_ext_[0]=*((short*)&intern_bus_can_rxbuff[2]);
     adc_buff_ext_[1]=*((short*)&intern_bus_can_rxbuff[4]);
     adc_buff_ext_[2]=*((short*)&intern_bus_can_rxbuff[6]);
	if((adc_buff_ext_[2]>=-50) && (adc_buff_ext_[2]<=100))
		{
		t_ext_can=adc_buff_ext_[2];
		t_ext_can_nd=0;
		}
		t_ext_can=adc_buff_ext_[2];
	//ext_can_cnt++;
	can_reset_cnt=0;
     }

if( ((intern_bus_can_rxbuff[0]&0x1f)==9)&&((intern_bus_can_rxbuff[1])==PUTTM) )
     {
     vvod_pos=intern_bus_can_rxbuff[2];
	//!!!ext_can_cnt=intern_bus_can_rxbuff[3];
	//!!!if(ext_can_cnt<10)bRESET_EXT=0;
	can_reset_cnt=0;
     }

if( ((intern_bus_can_rxbuff[0]&0x1f)==10)&&((intern_bus_can_rxbuff[1])==PUTTM) )
     {
     power_current=*((signed short*)&intern_bus_can_rxbuff[2]);
     power_summary=*((signed long*)&intern_bus_can_rxbuff[4]);
	//ext_can_cnt++;
	can_reset_cnt=0;
     }


if( ((intern_bus_can_rxbuff[0]&0x1f)==20)&&((intern_bus_can_rxbuff[1])==PUTTM) )
     {
     eb2_data[0]=intern_bus_can_rxbuff[2];
	eb2_data[1]=intern_bus_can_rxbuff[3];
     eb2_data[2]=intern_bus_can_rxbuff[4];
	eb2_data[3]=intern_bus_can_rxbuff[5];
	eb2_data[4]=intern_bus_can_rxbuff[6];
	eb2_data[5]=intern_bus_can_rxbuff[7];
     power_current=*((signed short*)&intern_bus_can_rxbuff[2]);
     power_summary=*((signed long*)&intern_bus_can_rxbuff[4]);

	 can_reset_cnt=0;
     }

if( ((intern_bus_can_rxbuff[0]&0x1f)==21)&&((intern_bus_can_rxbuff[1])==PUTTM) )
     {
     eb2_data[6]=intern_bus_can_rxbuff[2];
	eb2_data[7]=intern_bus_can_rxbuff[3];
     eb2_data[8]=intern_bus_can_rxbuff[4];
	eb2_data[9]=intern_bus_can_rxbuff[5];
	eb2_data[10]=intern_bus_can_rxbuff[6];
	eb2_data[11]=intern_bus_can_rxbuff[7];
	eb2_data_short[6]=*((short*)&eb2_data[6]);

	can_reset_cnt=0;
     }

if( ((intern_bus_can_rxbuff[0]&0x1f)==22)&&((intern_bus_can_rxbuff[1])==PUTTM) )
     {
     eb2_data[12]=intern_bus_can_rxbuff[2];
	eb2_data[13]=intern_bus_can_rxbuff[3];
     eb2_data[14]=intern_bus_can_rxbuff[4];
	eb2_data[15]=intern_bus_can_rxbuff[5];
	eb2_data[16]=intern_bus_can_rxbuff[6];
	eb2_data[17]=intern_bus_can_rxbuff[7];
	eb2_data_short[0]=*((short*)&eb2_data[12]);
	eb2_data_short[1]=*((short*)&eb2_data[14]);
	eb2_data_short[2]=*((short*)&eb2_data[16]);

	can_reset_cnt=0;
     }

if( ((intern_bus_can_rxbuff[0]&0x1f)==23)&&((intern_bus_can_rxbuff[1])==PUTTM) )
     {
     eb2_data[18]=intern_bus_can_rxbuff[2];
	eb2_data[19]=intern_bus_can_rxbuff[3];
     eb2_data[20]=intern_bus_can_rxbuff[4];
	eb2_data[21]=intern_bus_can_rxbuff[5];
	eb2_data[22]=intern_bus_can_rxbuff[6];
	eb2_data[23]=intern_bus_can_rxbuff[7];
	eb2_data_short[3]=*((short*)&eb2_data[18]);
	eb2_data_short[4]=*((short*)&eb2_data[20]);
	eb2_data_short[5]=*((short*)&eb2_data[22]);

	can_reset_cnt=0;
     }

if( (intern_bus_can_rxbuff[1]==PUTTM_MAKB1)/*&&(intern_bus_can_rxbuff[0]>=0)*/&&(intern_bus_can_rxbuff[0]<=3))
     {
	makb[intern_bus_can_rxbuff[0]]._U[0]=*((short*)&intern_bus_can_rxbuff[2]);
	makb[intern_bus_can_rxbuff[0]]._U[1]=*((short*)&intern_bus_can_rxbuff[4]);
	makb[intern_bus_can_rxbuff[0]]._U[2]=*((short*)&intern_bus_can_rxbuff[6]);

	makb[intern_bus_can_rxbuff[0]]._Ub[0]=makb[intern_bus_can_rxbuff[0]]._U[0];
	if(makb[intern_bus_can_rxbuff[0]]._Ub[0]<0)makb[intern_bus_can_rxbuff[0]]._Ub[0]=0;
	makb[intern_bus_can_rxbuff[0]]._Ub[1]=makb[intern_bus_can_rxbuff[0]]._U[1]-makb[intern_bus_can_rxbuff[0]]._U[0];
	if(makb[intern_bus_can_rxbuff[0]]._Ub[1]<0)makb[intern_bus_can_rxbuff[0]]._Ub[1]=0;
	makb[intern_bus_can_rxbuff[0]]._Ub[2]=makb[intern_bus_can_rxbuff[0]]._U[2]-makb[intern_bus_can_rxbuff[0]]._U[1];
	if(makb[intern_bus_can_rxbuff[0]]._Ub[2]<0)makb[intern_bus_can_rxbuff[0]]._Ub[2]=0;

	makb[intern_bus_can_rxbuff[0]]._cnt=0;
     }

if( (intern_bus_can_rxbuff[1]==PUTTM_MAKB2)/*&&(intern_bus_can_rxbuff[0]>=0)*/&&(intern_bus_can_rxbuff[0]<=3))
     {
	makb[intern_bus_can_rxbuff[0]]._U[3]=*((short*)&intern_bus_can_rxbuff[2]);
	makb[intern_bus_can_rxbuff[0]]._U[4]=*((short*)&intern_bus_can_rxbuff[4]);
	makb[intern_bus_can_rxbuff[0]]._T[0]=(signed short)(*((signed char*)&intern_bus_can_rxbuff[6]));
	makb[intern_bus_can_rxbuff[0]]._T[1]=(signed short)(*((signed char*)&intern_bus_can_rxbuff[7]));

	makb[intern_bus_can_rxbuff[0]]._Ub[3]=makb[intern_bus_can_rxbuff[0]]._U[3]-makb[intern_bus_can_rxbuff[0]]._U[2];
	if(makb[intern_bus_can_rxbuff[0]]._Ub[3]<0)makb[intern_bus_can_rxbuff[0]]._Ub[3]=0;
	makb[intern_bus_can_rxbuff[0]]._Ub[4]=makb[intern_bus_can_rxbuff[0]]._U[4]-makb[intern_bus_can_rxbuff[0]]._U[3];
	if(makb[intern_bus_can_rxbuff[0]]._Ub[4]<0)makb[intern_bus_can_rxbuff[0]]._Ub[4]=0;

	makb[intern_bus_can_rxbuff[0]]._cnt=0;
     }

if( (intern_bus_can_rxbuff[1]==PUTTM_MAKB3)/*&&(intern_bus_can_rxbuff[0]>=0)*/&&(intern_bus_can_rxbuff[0]<=3))
     {
	makb[intern_bus_can_rxbuff[0]]._T[2]=(signed short)(*((signed char*)&intern_bus_can_rxbuff[2]));
	makb[intern_bus_can_rxbuff[0]]._T[3]=(signed short)(*((signed char*)&intern_bus_can_rxbuff[3]));
	makb[intern_bus_can_rxbuff[0]]._T[4]=(signed short)(*((signed char*)&intern_bus_can_rxbuff[4]));

	if(intern_bus_can_rxbuff[5]&0x01)makb[intern_bus_can_rxbuff[0]]._T_nd[0]=1;
	else makb[intern_bus_can_rxbuff[0]]._T_nd[0]=0;
	if(intern_bus_can_rxbuff[5]&0x02)makb[intern_bus_can_rxbuff[0]]._T_nd[1]=1;
	else makb[intern_bus_can_rxbuff[0]]._T_nd[1]=0;
	if(intern_bus_can_rxbuff[5]&0x04)makb[intern_bus_can_rxbuff[0]]._T_nd[2]=1;
	else makb[intern_bus_can_rxbuff[0]]._T_nd[2]=0;
	if(intern_bus_can_rxbuff[5]&0x08)makb[intern_bus_can_rxbuff[0]]._T_nd[3]=1;
	else makb[intern_bus_can_rxbuff[0]]._T_nd[3]=0;
	if(intern_bus_can_rxbuff[5]&0x10)makb[intern_bus_can_rxbuff[0]]._T_nd[4]=1;
	else makb[intern_bus_can_rxbuff[0]]._T_nd[4]=0;

	makb[intern_bus_can_rxbuff[0]]._cnt=0;
     }

	
if((intern_bus_can_rxbuff[1]&0xf8)==PUT_LB_TM1)
     {
	char temp;
	temp=intern_bus_can_rxbuff[1]&0x07;
	
	if(temp==0) //у нас только одна батарея
		{	
		lakb_damp[temp][0]=intern_bus_can_rxbuff[0];
		mem_copy(&lakb_damp[temp][1],&intern_bus_can_rxbuff[2],6);
	
		//!!!ccc_plazma[0]++;
		//!!!ccc_plazma[7]=temp;
		//!!!li_bat._canErrorCnt=0;
		//!!!li_bat._canError=0;
		}
	}	

if((intern_bus_can_rxbuff[1]&0xf8)==PUT_LB_TM2)
     {
	char temp;
	temp=intern_bus_can_rxbuff[1]&0x07;
	
	if(temp==0) //у нас только одна батарея
		{		
		lakb_damp[temp][7]=intern_bus_can_rxbuff[0];
		mem_copy(&lakb_damp[temp][8],&intern_bus_can_rxbuff[2],6);
		
		//!!!ccc_plazma[1]++;
		//!!!ccc_plazma[8]=temp;
		//!!!li_bat._canErrorCnt=0;
		//!!!li_bat._canError=0;
		}
	}

if((intern_bus_can_rxbuff[1]&0xf8)==PUT_LB_TM3)
     {
	char temp;
	temp=intern_bus_can_rxbuff[1]&0x07;

	if(temp==0) //у нас только одна батарея
		{
		lakb_damp[temp][14]=intern_bus_can_rxbuff[0];
		mem_copy(&lakb_damp[temp][15],&intern_bus_can_rxbuff[2],6);
		
		//!!!ccc_plazma[2]++;
		//!!!ccc_plazma[9]=temp;
		//!!!li_bat._canErrorCnt=0;
		//!!!li_bat._canError=0;
		}
	}	

if((intern_bus_can_rxbuff[1]&0xf8)==PUT_LB_TM4)
     {
	char temp;
	temp=intern_bus_can_rxbuff[1]&0x07;
	
	if(temp==0) //у нас только одна батарея
		{
		lakb_damp[temp][21]=intern_bus_can_rxbuff[0];
		mem_copy(&lakb_damp[temp][22],&intern_bus_can_rxbuff[2],6);
		
		//!!!ccc_plazma[3]++;
		//!!!ccc_plazma[10]=temp;
		//!!!li_bat._canErrorCnt=0;
		//!!!li_bat._canError=0;
		}
	}

if((intern_bus_can_rxbuff[1]&0xf8)==PUT_LB_TM5)
     {
	char temp;
	temp=intern_bus_can_rxbuff[1]&0x07;

	if(temp==0) //у нас только одна батарея
		{		
		lakb_damp[temp][28]=intern_bus_can_rxbuff[0];
		mem_copy(&lakb_damp[temp][29],&intern_bus_can_rxbuff[2],6);

		//!!!ccc_plazma[4]++;
		//!!!ccc_plazma[11]=temp;
		//!!!li_bat._canErrorCnt=0;
		//!!!li_bat._canError=0;
		}
	}

if((intern_bus_can_rxbuff[1]&0xf8)==PUT_LB_TM6)
     {
	char temp;
	temp=intern_bus_can_rxbuff[1]&0x07;
		
	if(temp==0) //у нас только одна батарея
		{
		lakb_damp[temp][35]=intern_bus_can_rxbuff[0];
		mem_copy(&lakb_damp[temp][36],&intern_bus_can_rxbuff[2],6);
		
		//!!!ccc_plazma[5]++;
		//!!!ccc_plazma[12]=temp;
		//!!!li_bat._canErrorCnt=0;
		//!!!li_bat._canError=0;	
		}
	}

			

}



//END
