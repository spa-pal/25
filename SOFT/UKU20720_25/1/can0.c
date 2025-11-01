#include "global_include.h"

//#include "gd32f20x_can.h"
#include "stdint.h"
#include "can0.h"
#include "cmd.h"
//#include "main.h"
#include "mess.h"
#include "avar_hndl.h"
#include "eeprom_map.h"	

char bCAN0_IN;
char RXBUFF[10],TXBUFF[40];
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
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
void CAN0_RX0_IRQHandler(void)
{
can_message_receive(CAN0, CAN_FIFO0, &receive_message);


can0_indata_copy((char*)receive_message.rx_data);
}
