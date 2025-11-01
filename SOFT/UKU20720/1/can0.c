#include "gd32f20x_can.h"
#include "stdint.h"
#include "can0.h"
#include "cmd.h"
#include "main.h"
#include "mess.h"
#include "avar_hndl.h"
#include "eeprom_map.h"	

char bCAN0_IN;
char RXBUFF[40],TXBUFF[40];
char can_reset_cnt=0;
can_trasnmit_message_struct     transmit_message;
can_receive_message_struct      receive_message;

//-----------------------------------------------
void can0_init(void)
{
can_parameter_struct can_parameter;
can_filter_parameter_struct can_filter;


rcu_periph_clock_enable(RCU_GPIOA);
rcu_periph_clock_enable(RCU_AF);
    
/* configure CAN0 GPIO */
gpio_init(GPIOA,GPIO_MODE_IPU,GPIO_OSPEED_50MHZ,GPIO_PIN_11);
gpio_init(GPIOA,GPIO_MODE_AF_PP,GPIO_OSPEED_50MHZ,GPIO_PIN_12);


/* enable CAN clock */
rcu_periph_clock_enable(RCU_CAN0);

/* deinitialize CAN register */
can_deinit(CAN0);
    
/* initialize CAN parameters */
can_parameter.time_triggered=DISABLE;
can_parameter.auto_bus_off_recovery=DISABLE;
can_parameter.auto_wake_up=DISABLE;
can_parameter.auto_retrans=DISABLE;
can_parameter.rec_fifo_overwrite=DISABLE;
can_parameter.trans_fifo_order=DISABLE;
can_parameter.working_mode=CAN_NORMAL_MODE;
can_parameter.resync_jump_width=CAN_BT_SJW_1TQ;
can_parameter.time_segment_1=CAN_BT_BS1_5TQ;
can_parameter.time_segment_2=CAN_BT_BS2_4TQ;
can_parameter.prescaler =96;			//62.5 
    
 
/* initialize CAN */
can_init(CAN0, &can_parameter);
    
/* initialize filter */ 
can_filter.filter_number=0;
can_filter.filter_mode = CAN_FILTERMODE_MASK;
can_filter.filter_bits = CAN_FILTERBITS_32BIT;
can_filter.filter_list_high = (((uint32_t)0x18e<<21)&0xffff0000)>>16;
can_filter.filter_list_low = 0x0000;
can_filter.filter_mask_high = 0xffff;
can_filter.filter_mask_low = 0xffff;
can_filter.filter_fifo_number = CAN_FIFO0;
can_filter.filter_enable=ENABLE;
    
can_filter_init(&can_filter);
    
nvic_irq_enable(CAN0_RX0_IRQn,0,0); 

can_interrupt_enable(CAN0, CAN_INTEN_RFNEIE0);   

}

//-----------------------------------------------
void can0_out(char dat0,char dat1,char dat2,char dat3,char dat4,char dat5,char dat6,char dat7)
{
can_trasnmit_message_struct     transmit_message;

//new_rotor[0]++;
//can1_info[ptr_can1_tx_wr]=((8UL)<<16)&0x000f0000UL;
transmit_message.tx_ft = CAN_FT_DATA;
transmit_message.tx_ff = CAN_FF_STANDARD;
transmit_message.tx_dlen = 8;
//can1_id[ptr_can1_tx_wr]=0x0000009eUL;
transmit_message.tx_sfid = 0x009e;
transmit_message.tx_efid = 0x00;
//*((char*)&can1_data[ptr_can1_tx_wr])=dat0;
//*(((char*)&can1_data[ptr_can1_tx_wr])+1)=dat1;
//*(((char*)&can1_data[ptr_can1_tx_wr])+2)=dat2;
//*(((char*)&can1_data[ptr_can1_tx_wr])+3)=dat3;
//*((char*)&can1_datb[ptr_can1_tx_wr])=dat4;
//*(((char*)&can1_datb[ptr_can1_tx_wr])+1)=dat5;
//*(((char*)&can1_datb[ptr_can1_tx_wr])+2)=dat6;
//*(((char*)&can1_datb[ptr_can1_tx_wr])+3)=dat7;
transmit_message.tx_data[0] = dat0;
transmit_message.tx_data[1] = dat1;
transmit_message.tx_data[2] = dat2;
transmit_message.tx_data[3] = dat3;
transmit_message.tx_data[4] = dat4;
transmit_message.tx_data[5] = dat5;
transmit_message.tx_data[6] = dat6;
transmit_message.tx_data[7] = dat7;
	
//ptr_can1_tx_wr++;
//if(ptr_can1_tx_wr>=8)ptr_can1_tx_wr=0;


//if(bOUT_FREE)
	//{
	//rotor_rotor_rotor[1]++;
//	new_rotor[1]++;
	//LPC_CAN1->TFI1=can1_info[ptr_can1_tx_rd];
     //LPC_CAN1->TID1=can1_id[ptr_can1_tx_rd];
     //LPC_CAN1->TDA1=can1_data[ptr_can1_tx_rd];
     //LPC_CAN1->TDB1=can1_datb[ptr_can1_tx_rd];
     //LPC_CAN1->CMR=0x00000021;
     //ptr_can1_tx_rd++;
     //if(ptr_can1_tx_rd>=8)ptr_can1_tx_rd=0;
     //bOUT_FREE=0;	
	//}
	

can_message_transmit(CAN0, &transmit_message);
	
}

//-----------------------------------------------
void can0_in_an(void)
{
char i;
//signed short temp_SS;
char slave_num;

//if(!bIN2) goto CAN_IN_AN1_end; 

//can_debug_plazma[1][2]++;
//can_rotor[1]++;

if (RXBUFF[0]==PUT_LVBD) {
	no_lvbd=0;
	if(RXBUFF[1]==0) {
	  	lvbd_Uload=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		lvbd_Uakb=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		LVBD_status=RXBUFF[6];
		LVBD_num_meas=RXBUFF[7];
	}
	else if(RXBUFF[1]==1) {
	  	LVBD_porog_U1=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		LVBD_porog_U2=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		LVBD_Uload_rele_en=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==2) {
	  	LVBD_speed_rs485=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		LVBD_adress_rs485=RXBUFF[4];
		LVBD_mode_rele_enable=RXBUFF[5];
		ver_soft_lvbd=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==3) {
		LVBD_Uakb_rele_en=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
	}
}

// oleg_start
//rki_1_s
if (RXBUFF[0]==0xE7) { 
	no_rki=0;
	if(RXBUFF[1]==0) { type_rki=1;
		r_iz_plus=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		r_iz_minus=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		r_iz_porog_pred=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==1) {
		r_iz_porog_error=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		v_plus=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		v_minus=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
		if(v_plus>v_minus) u_asymmetry=v_plus-v_minus; //o_3
		else u_asymmetry=v_minus-v_plus;			   //o_3
		Ubus=v_minus+v_plus;			   				//o_3
	} 
	else if(RXBUFF[1]==2) {
		asymmetry=RXBUFF[2];
		sk1_24=RXBUFF[3];
		sk1_24=sk1_24<<16;
		sk1_24=sk1_24+((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		count_Iddt=RXBUFF[6];
		ddt_error=RXBUFF[7];
	}
	else if(RXBUFF[1]==3) {
		Iddt_porog_pred=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		Iddt_porog_error=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		n_error_ddt_uku=RXBUFF[6];
		u_rki=RXBUFF[7];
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
	else if(RXBUFF[1]==4) {
		Rddt[0][0]=RXBUFF[2];
		Rddt[0][1]=RXBUFF[3];
		Rddt[0][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[0][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==5) {
		Rddt[1][0]=RXBUFF[2];
		Rddt[1][1]=RXBUFF[3];
		Rddt[1][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[1][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==6) {
		Rddt[2][0]=RXBUFF[2];
		Rddt[2][1]=RXBUFF[3];
		Rddt[2][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[2][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==7) {
		Rddt[3][0]=RXBUFF[2];
		Rddt[3][1]=RXBUFF[3];
		Rddt[3][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[3][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==8) {
		Rddt[4][0]=RXBUFF[2];
		Rddt[4][1]=RXBUFF[3];
		Rddt[4][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[4][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==9) {
		Rddt[5][0]=RXBUFF[2];
		Rddt[5][1]=RXBUFF[3];
		Rddt[5][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[5][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==10) {
		Rddt[6][0]=RXBUFF[2];
		Rddt[6][1]=RXBUFF[3];
		Rddt[6][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[6][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==11) {
		Rddt[7][0]=RXBUFF[2];
		Rddt[7][1]=RXBUFF[3];
		Rddt[7][2]=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		Rddt[7][3]=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==12) {
		status_izm_r=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		sk_alarm=((unsigned int)RXBUFF[4]<<16)+((unsigned int)RXBUFF[5]<<8) + RXBUFF[6];

		//o_3_s
		for(i=0;i<24;i++){
			if(sk_alarm & 0x01UL<<i) sk_alarm_table[i]=1;
			else sk_alarm_table[i]=0;
		}
		//o_3_e	 
		asymmetry_porog=RXBUFF[7];
	}
	else if(RXBUFF[1]==13) {
		porog_u_in=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		u_asymmetry_porog_up=RXBUFF[4];
		u_asymmetry_porog=RXBUFF[5];
		u_asymmetry_porog_down=RXBUFF[6];
		ver_soft=RXBUFF[7];
	}
	
	//***************************
	else if(RXBUFF[1]==200) { type_rki=0;
		r_iz_plus=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		r_iz_minus=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		r_iz_porog_pred=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==201) {
		r_iz_porog_error=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		v_plus=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		v_minus=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
		if(v_plus>v_minus) u_asymmetry=v_plus-v_minus; //o_3
		else u_asymmetry=v_minus-v_plus;			   //o_3
		Ubus=v_minus+v_plus;			   				//o_3
	}
	else if(RXBUFF[1]==202) {
		asymmetry=RXBUFF[2];
		porog_u_in=((unsigned short)RXBUFF[3]<<8)+RXBUFF[4];
		asymmetry_porog=RXBUFF[5];
		status_izm_r=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==203) {
		u_asymmetry_porog_up=RXBUFF[2];
		u_asymmetry_porog=RXBUFF[3];
		u_asymmetry_porog_down=RXBUFF[4];
		ver_soft=RXBUFF[5];
		u_rki=RXBUFF[6];
	}
	
	
//status_izm_r=0x3f;
//sk_alarm=0xFFffff;
//status_di1=0xFFffff;
//status_di2=0xFFffff;	
}  //rki_1_e
else if (RXBUFF[0]==0xE6) {	  // i?eai io naoaauo aoiaia
	no_net_in=0;
	if(RXBUFF[1]==0) {
		net_in_u1_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_u1_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_u1_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==1) {
		net_in_i1_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_i1_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_i1_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	} 
	else if(RXBUFF[1]==2) {
		net_in_p1_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_p1_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_p1_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==3) {
	   	net_in_s1_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_s1_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_s1_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==4) {
		net_in_u2_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_u2_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_u2_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==5) {
		net_in_i2_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_i2_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_i2_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	} 
	else if(RXBUFF[1]==6) {
		net_in_p2_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_p2_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_p2_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==7) {
	   	net_in_s2_a=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_s2_b=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		net_in_s2_c=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==8) {
		net_in_f1=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		net_in_f2=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		priority_net_in=RXBUFF[6];
		hysteresis_net_in=RXBUFF[7];
	}
	else if(RXBUFF[1]==9) {
		u_min_net_in=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		u_max_net_in=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		i_min_net_in=((unsigned short)RXBUFF[6]<<8)+RXBUFF[7];
	}
	else if(RXBUFF[1]==10) {
		t_inclusion_net_in=((unsigned short)RXBUFF[2]<<8)+RXBUFF[3];
		t_shutdown_net_in=((unsigned short)RXBUFF[4]<<8)+RXBUFF[5];
		
	}

	
}
// oleg_end

if((((RXBUFF[0]==sub_ind1)&&(ind==iK_bps))||((RXBUFF[0]==uavt_bps_pntr)&&(uavt_set_stat==uassSTEP3)))&&(RXBUFF[1]==PUTID)&&(RXBUFF[2]==0xdd)&&(RXBUFF[3]==0xdd)/*&&(sub_ind==6)*/)
	{
	mess_send(MESS2IND_HNDL,PARAM_U_AVT_GOOD,0,10);
	can_reset_cnt=0;
	}


if((RXBUFF[1]==PUTTM1)&&((RXBUFF[0]&0x1f)>=0)&&((RXBUFF[0]&0x1f)<32))
     {
	//can_debug_plazma[1][2]++;
     slave_num=RXBUFF[0]&0x1f;
     
    if((RXBUFF[0]&0xe0)==0)bps[slave_num]._device=dSRC;
    else if((RXBUFF[0]&0xe0)==0x40)bps[slave_num]._device=dINV;
     	
	bps[slave_num]._buff[0]=RXBUFF[2]; 
	bps[slave_num]._buff[1]=RXBUFF[3];
	bps[slave_num]._buff[2]=RXBUFF[4];
	bps[slave_num]._buff[3]=RXBUFF[5];
	bps[slave_num]._buff[4]=RXBUFF[6];
	bps[slave_num]._buff[5]=RXBUFF[7];


/*	can_slot[slave_num,0]=RXBUFF[0];
	can_slot[slave_num,1]=RXBUFF[1];
	can_slot[slave_num,2]=RXBUFF[2];
	can_slot[slave_num,3]=RXBUFF[3];
	can_slot[slave_num,4]=RXBUFF[4];
	can_slot[slave_num,5]=RXBUFF[5];
	can_slot[slave_num,6]=RXBUFF[6];
	can_slot[slave_num,7]=RXBUFF[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10;
	
 	if((bps[slave_num]._cnt==0)&&(bps[slave_num]._av&(1<<3))) avar_bps_hndl(slave_num,3,0);

	can_reset_cnt=0;
     }

if((RXBUFF[1]==PUTTM2)&&((RXBUFF[0]&0x1f)>=0)&&((RXBUFF[0]&0x1f)<32))
 	{
     slave_num=RXBUFF[0]&0x1f;  

    if((RXBUFF[0]&0xe0)==0)bps[slave_num]._device=dSRC;
    else if((RXBUFF[0]&0xe0)==0x40)bps[slave_num]._device=dINV;
     
	bps[slave_num]._buff[6]=RXBUFF[2]; 
	bps[slave_num]._buff[7]=RXBUFF[3];
	bps[slave_num]._buff[8]=RXBUFF[4];
	bps[slave_num]._buff[9]=RXBUFF[5];
	bps[slave_num]._buff[10]=RXBUFF[6];
	bps[slave_num]._buff[11]=RXBUFF[7];	


/*	can_slot[slave_num,8]=RXBUFF[0];
	can_slot[slave_num,9]=RXBUFF[1];
	can_slot[slave_num,10]=RXBUFF[2];
	can_slot[slave_num,11]=RXBUFF[3];
	can_slot[slave_num,12]=RXBUFF[4];
	can_slot[slave_num,13]=RXBUFF[5];
	can_slot[slave_num,14]=RXBUFF[6];
	can_slot[slave_num,15]=RXBUFF[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
   	}


if((RXBUFF[1]==PUTTM_IBATMETER)&&((RXBUFF[0]&0x1f)>=0)&&((RXBUFF[0]&0x1f)<12))
 	{
    slave_num=RXBUFF[0]&0x1f;  

    bps[slave_num]._device=dIBAT_METR;
         
	bps[slave_num]._buff[0]=RXBUFF[2]; 
	bps[slave_num]._buff[1]=RXBUFF[3];
	bps[slave_num]._buff[2]=RXBUFF[4];
	bps[slave_num]._buff[3]=RXBUFF[5];
	bps[slave_num]._buff[4]=RXBUFF[6];
	bps[slave_num]._buff[5]=RXBUFF[7];	


/*	can_slot[slave_num,8]=RXBUFF[0];
	can_slot[slave_num,9]=RXBUFF[1];
	can_slot[slave_num,10]=RXBUFF[2];
	can_slot[slave_num,11]=RXBUFF[3];
	can_slot[slave_num,12]=RXBUFF[4];
	can_slot[slave_num,13]=RXBUFF[5];
	can_slot[slave_num,14]=RXBUFF[6];
	can_slot[slave_num,15]=RXBUFF[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
	ibat_metr_cnt[0]=0;
   	}

if((RXBUFF[1]==PUTTM_IBATMETER)&&(RXBUFF[0]==PUTTM_IBATMETER))
 	{
	ibat_metr_buff_[0][0]=((signed long)RXBUFF[2])+(((signed long)RXBUFF[3])<<8);
	ibat_metr_buff_[0][1]=((signed long)RXBUFF[4])+(((signed long)RXBUFF[5])<<8);
	bIBAT_SMKLBR[0]=((signed short)RXBUFF[6])+(((signed short)RXBUFF[7])<<8);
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

if((RXBUFF[1]==PUTTM_IBATMETER2)&&(RXBUFF[0]==PUTTM_IBATMETER2))
 	{
	ibat_metr_buff_[1][0]=((signed long)RXBUFF[2])+(((signed long)RXBUFF[3])<<8);
	ibat_metr_buff_[1][1]=((signed long)RXBUFF[4])+(((signed long)RXBUFF[5])<<8);
	bIBAT_SMKLBR[1]=((signed short)RXBUFF[6])+(((signed short)RXBUFF[7])<<8);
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

if((RXBUFF[1]==PUTTM_NET)&&((RXBUFF[0]&0x1f)>=0)&&((RXBUFF[0]&0x1f)<12))
 	{
    slave_num=RXBUFF[0]&0x1f;  

    bps[slave_num]._device=dNET_METR;
         
	bps[slave_num]._buff[0]=RXBUFF[2]; 
	bps[slave_num]._buff[1]=RXBUFF[3];
	bps[slave_num]._buff[2]=RXBUFF[4];
	bps[slave_num]._buff[3]=RXBUFF[5];
	bps[slave_num]._buff[4]=RXBUFF[6];
	bps[slave_num]._buff[5]=RXBUFF[7];	


/*	can_slot[slave_num,8]=RXBUFF[0];
	can_slot[slave_num,9]=RXBUFF[1];
	can_slot[slave_num,10]=RXBUFF[2];
	can_slot[slave_num,11]=RXBUFF[3];
	can_slot[slave_num,12]=RXBUFF[4];
	can_slot[slave_num,13]=RXBUFF[5];
	can_slot[slave_num,14]=RXBUFF[6];
	can_slot[slave_num,15]=RXBUFF[7]; */
	
	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
   	}


if((RXBUFF[1]==PUTTM_NET1)&&((RXBUFF[0]&0x1f)>=0)&&((RXBUFF[0]&0x1f)<12))
 	{
    slave_num=RXBUFF[0]&0x1f;  

    bps[slave_num]._device=dNET_METR;
         
	bps[slave_num]._buff[6]=RXBUFF[2]; 
	bps[slave_num]._buff[7]=RXBUFF[3];
	
	//net_F= RXBUFF[2]+ (RXBUFF[3]*256);

	bps[slave_num]._cnt=0;
	bps[slave_num]._is_on_cnt=10; 

   	//if((src[slave_num]._cnt==0)&&(src[slave_num]._av_net)) avar_s_hndl(slave_num,3,0); 
	can_reset_cnt=0;
   	}

if( (RXBUFF[0]==MEM_KF)&&(RXBUFF[1]==1)&&(RXBUFF[2]==1))
     {
     power_summary_tempo=*((signed short*)&RXBUFF[3]);
     power_current_tempo=*((signed short*)&RXBUFF[5]);
	//ext_can_cnt++;
	can_reset_cnt=0;
     }


if( ((RXBUFF[0]&0x1f)==8)&&((RXBUFF[1])==PUTTM) )
     {
     adc_buff_ext_[0]=*((short*)&RXBUFF[2]);
     adc_buff_ext_[1]=*((short*)&RXBUFF[4]);
     adc_buff_ext_[2]=*((short*)&RXBUFF[6]);
	if((adc_buff_ext_[2]>=-50) && (adc_buff_ext_[2]<=100))
		{
		t_ext_can=adc_buff_ext_[2];
		t_ext_can_nd=0;
		}
		t_ext_can=adc_buff_ext_[2];
	//ext_can_cnt++;
	can_reset_cnt=0;
     }


if( ((RXBUFF[0]&0x1f)==10)&&((RXBUFF[1])==PUTTM) )
     {
     power_current=*((signed short*)&RXBUFF[2]);
     power_summary=*((signed long*)&RXBUFF[4]);
	//ext_can_cnt++;
	can_reset_cnt=0;
     }


if( ((RXBUFF[0]&0x1f)==20)&&((RXBUFF[1])==PUTTM) )
     {
     eb2_data[0]=RXBUFF[2];
	eb2_data[1]=RXBUFF[3];
     eb2_data[2]=RXBUFF[4];
	eb2_data[3]=RXBUFF[5];
	eb2_data[4]=RXBUFF[6];
	eb2_data[5]=RXBUFF[7];
     power_current=*((signed short*)&RXBUFF[2]);
     power_summary=*((signed long*)&RXBUFF[4]);

	 can_reset_cnt=0;
     }

if( ((RXBUFF[0]&0x1f)==21)&&((RXBUFF[1])==PUTTM) )
     {
     eb2_data[6]=RXBUFF[2];
	eb2_data[7]=RXBUFF[3];
     eb2_data[8]=RXBUFF[4];
	eb2_data[9]=RXBUFF[5];
	eb2_data[10]=RXBUFF[6];
	eb2_data[11]=RXBUFF[7];
	eb2_data_short[6]=*((short*)&eb2_data[6]);

	can_reset_cnt=0;
     }

if( ((RXBUFF[0]&0x1f)==22)&&((RXBUFF[1])==PUTTM) )
     {
     eb2_data[12]=RXBUFF[2];
	eb2_data[13]=RXBUFF[3];
     eb2_data[14]=RXBUFF[4];
	eb2_data[15]=RXBUFF[5];
	eb2_data[16]=RXBUFF[6];
	eb2_data[17]=RXBUFF[7];
	eb2_data_short[0]=*((short*)&eb2_data[12]);
	eb2_data_short[1]=*((short*)&eb2_data[14]);
	eb2_data_short[2]=*((short*)&eb2_data[16]);

	can_reset_cnt=0;
     }

if( ((RXBUFF[0]&0x1f)==23)&&((RXBUFF[1])==PUTTM) )
     {
     eb2_data[18]=RXBUFF[2];
	eb2_data[19]=RXBUFF[3];
     eb2_data[20]=RXBUFF[4];
	eb2_data[21]=RXBUFF[5];
	eb2_data[22]=RXBUFF[6];
	eb2_data[23]=RXBUFF[7];
	eb2_data_short[3]=*((short*)&eb2_data[18]);
	eb2_data_short[4]=*((short*)&eb2_data[20]);
	eb2_data_short[5]=*((short*)&eb2_data[22]);

	can_reset_cnt=0;
     }

if( (RXBUFF[1]==PUTTM_MAKB1)/*&&(RXBUFF[0]>=0)*/&&(RXBUFF[0]<=3))
     {
	makb[RXBUFF[0]]._U[0]=*((short*)&RXBUFF[2]);
	makb[RXBUFF[0]]._U[1]=*((short*)&RXBUFF[4]);
	makb[RXBUFF[0]]._U[2]=*((short*)&RXBUFF[6]);

	makb[RXBUFF[0]]._Ub[0]=makb[RXBUFF[0]]._U[0];
	if(makb[RXBUFF[0]]._Ub[0]<0)makb[RXBUFF[0]]._Ub[0]=0;
	makb[RXBUFF[0]]._Ub[1]=makb[RXBUFF[0]]._U[1]-makb[RXBUFF[0]]._U[0];
	if(makb[RXBUFF[0]]._Ub[1]<0)makb[RXBUFF[0]]._Ub[1]=0;
	makb[RXBUFF[0]]._Ub[2]=makb[RXBUFF[0]]._U[2]-makb[RXBUFF[0]]._U[1];
	if(makb[RXBUFF[0]]._Ub[2]<0)makb[RXBUFF[0]]._Ub[2]=0;

	makb[RXBUFF[0]]._cnt=0;
     }

if( (RXBUFF[1]==PUTTM_MAKB2)/*&&(RXBUFF[0]>=0)*/&&(RXBUFF[0]<=3))
     {
	makb[RXBUFF[0]]._U[3]=*((short*)&RXBUFF[2]);
	makb[RXBUFF[0]]._U[4]=*((short*)&RXBUFF[4]);
	makb[RXBUFF[0]]._T[0]=(signed short)(*((signed char*)&RXBUFF[6]));
	makb[RXBUFF[0]]._T[1]=(signed short)(*((signed char*)&RXBUFF[7]));

	makb[RXBUFF[0]]._Ub[3]=makb[RXBUFF[0]]._U[3]-makb[RXBUFF[0]]._U[2];
	if(makb[RXBUFF[0]]._Ub[3]<0)makb[RXBUFF[0]]._Ub[3]=0;
	makb[RXBUFF[0]]._Ub[4]=makb[RXBUFF[0]]._U[4]-makb[RXBUFF[0]]._U[3];
	if(makb[RXBUFF[0]]._Ub[4]<0)makb[RXBUFF[0]]._Ub[4]=0;

	makb[RXBUFF[0]]._cnt=0;
     }

if( (RXBUFF[1]==PUTTM_MAKB3)/*&&(RXBUFF[0]>=0)*/&&(RXBUFF[0]<=3))
     {
	makb[RXBUFF[0]]._T[2]=(signed short)(*((signed char*)&RXBUFF[2]));
	makb[RXBUFF[0]]._T[3]=(signed short)(*((signed char*)&RXBUFF[3]));
	makb[RXBUFF[0]]._T[4]=(signed short)(*((signed char*)&RXBUFF[4]));

	if(RXBUFF[5]&0x01)makb[RXBUFF[0]]._T_nd[0]=1;
	else makb[RXBUFF[0]]._T_nd[0]=0;
	if(RXBUFF[5]&0x02)makb[RXBUFF[0]]._T_nd[1]=1;
	else makb[RXBUFF[0]]._T_nd[1]=0;
	if(RXBUFF[5]&0x04)makb[RXBUFF[0]]._T_nd[2]=1;
	else makb[RXBUFF[0]]._T_nd[2]=0;
	if(RXBUFF[5]&0x08)makb[RXBUFF[0]]._T_nd[3]=1;
	else makb[RXBUFF[0]]._T_nd[3]=0;
	if(RXBUFF[5]&0x10)makb[RXBUFF[0]]._T_nd[4]=1;
	else makb[RXBUFF[0]]._T_nd[4]=0;

	makb[RXBUFF[0]]._cnt=0;
     }	
}

//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
void CAN0_RX0_IRQHandler(void)
{
can_message_receive(CAN0, CAN_FIFO0, &receive_message);
can_rx_plazma++;
}
