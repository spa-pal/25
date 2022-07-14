#include "gd32f20x.h"
#include "main.h"
#include "mcu_depend_things.h"
#include "systick.h"

//-----------------------------------------------
//Внутренний АЦП MCU
// Канал 0 - 								\
// Канал 1 - out_U(JP4-4)					|
// Канал 2 - bps_U(JP4-3)					|
// Канал 3 - 								|
// Канал 4 - 								|
// Канал 5 - t_ext[1](на плате DT3)(JP4-9)		|
// Канал 6 - t_ext[0](на плате DT1)(JP4-11)		|
// Канал 7 - 								 > Для ЗВУ
// Канал 8 - 								|
// Канал 9 - 								|
// Канал 10 - 								|
// Канал 11 - СК№1(JP4-23) 					|
// Канал 12 - 								|
// Канал 13 - СК№2(JP4-22)					|
// Канал 14 - СК№4(JP4-20)					|
// Канал 15 - СК№3(JP4-21)					/

char const EXTERNAL_MUX_CONTROL_FOR_A_ADC_CHANNEL[]={	/**/EXT_MUX_CH0,EXT_MUX_CH6,EXT_MUX_CH4,/**/EXT_MUX_CH0,
											/**/EXT_MUX_CH0,EXT_MUX_CH2,EXT_MUX_CH1,/**/EXT_MUX_CH0,
											/**/EXT_MUX_CH0,/**/EXT_MUX_CH0,/**/EXT_MUX_CH0,/**/EXT_MUX_CH0,
											/**/EXT_MUX_CH0,/**/EXT_MUX_CH0,/**/EXT_MUX_CH0,/**/EXT_MUX_CH0};
char const INTERNAL_MUX_CONTROL_FOR_A_ADC_CHANNEL[]={	/**/0,ADC_CHANNEL_0,ADC_CHANNEL_0,/**/3,
											/**/0,ADC_CHANNEL_0,ADC_CHANNEL_0,/**/3,
											/**/0,/**/1,/**/2,ADC_CHANNEL_3,
											/**/0,ADC_CHANNEL_4,ADC_CHANNEL_5,ADC_CHANNEL_6};	

//-----------------------------------------------
//Инициализация АЦП
void adc_init(void)
{

rcu_periph_clock_enable(RCU_GPIOA); 
rcu_periph_clock_enable(RCU_GPIOE);
rcu_periph_clock_enable(RCU_ADC0);
rcu_adc_clock_config(RCU_CKADC_CKAPB2_DIV12);

gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_0|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6);
gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6);

//adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);
//adc_mode_config(ADC_MODE_FREE );

/* ADC SCAN function enable */
adc_special_function_config(ADC0, ADC_SCAN_MODE,ENABLE);
/* ADC trigger config */
adc_external_trigger_source_config(ADC0, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE);
/* ADC data alignment config */
adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);
/* ADC mode config */
adc_mode_config(ADC_MODE_FREE);
/* ADC channel length config */
adc_channel_length_config(ADC0, ADC_REGULAR_CHANNEL, 1);

/* ADC temperature sensor channel config */
//adc_inserted_channel_config(ADC0, 0, ADC_CHANNEL_16, ADC_SAMPLETIME_239POINT5);
/* ADC internal reference voltage channel config */
//adc_inserted_channel_config(ADC0, 1, ADC_CHANNEL_17, ADC_SAMPLETIME_239POINT5);
adc_regular_channel_config(ADC0, 0, ADC_CHANNEL_3, ADC_SAMPLETIME_239POINT5);

/* ADC external trigger enable */
adc_external_trigger_config(ADC0, ADC_REGULAR_CHANNEL, ENABLE);

/* ADC temperature and Vrefint enable */
//adc_tempsensor_vrefint_enable();
    
/* enable ADC interface */
adc_enable(ADC0);
delay_1ms(1);    
/* ADC calibration and reset calibration */
adc_calibration_enable(ADC0);
}

//-----------------------------------------------
//Периодическая обработка АЦП
void adc_hndl(void)
{
adc_plazma[0]++;

//adc_buff_[adc_ch]=ADC_RDATA(ADC0);

///adc_self_ch_disp[0]=abs(adc_self_ch_buff[1]-adc_self_ch_buff[0]);//adc_self_ch_buff[0]&0x0f80;
///adc_self_ch_disp[1]=abs(adc_self_ch_buff[2]-adc_self_ch_buff[1]);//adc_self_ch_buff[1]&0x0f80;
///adc_self_ch_disp[2]=abs(adc_self_ch_buff[2]-adc_self_ch_buff[0]);//adc_self_ch_buff[2]&0x0f80;

//adc_self_ch_disp[0]=adc_self_ch_buff[0]&0x0ff0;
//adc_self_ch_disp[1]=adc_self_ch_buff[1]&0x0ff0;
//adc_self_ch_disp[2]=adc_self_ch_buff[2]&0x0ff0;


///if(adc_self_ch_disp[2]<300)//==adc_self_ch_disp[2])
	///{
	///adc_result=adc_self_ch_buff[2];
	///} 
///else if(adc_self_ch_disp[1]<300)//==adc_self_ch_disp[2])
	///{
	///adc_result=adc_self_ch_buff[1];
	///}
///else if(adc_self_ch_disp[0]<300)//==adc_self_ch_disp[1])
	///{
	///adc_result=adc_self_ch_buff[0];
	///}

adc_result=ADC_RDATA(ADC0);

if(adc_ch_net)
	{
	main_power_buffer[0]+=(long)(adc_result);
	main_power_buffer[1]+=(long)(adc_result);
	main_power_buffer[2]+=(long)(adc_result);
	main_power_buffer[3]+=(long)(adc_result);

	adc_net_buff_cnt++;
	if(adc_net_buff_cnt>=0x1000)
		{
		adc_net_buff_cnt=0;
		}
	if((adc_net_buff_cnt&0x03ff)==0)
		{
		#ifdef UKU_220
		net_buff_=(short)((main_power_buffer[adc_net_buff_cnt>>10])>>11);
		#else
		#ifdef UKU_220_V2
		net_buff_=(short)((main_power_buffer[adc_net_buff_cnt>>10])>>11);
		#else
		net_buff_=(short)((main_power_buffer[adc_net_buff_cnt>>10])>>8);
		#endif
		#endif
		main_power_buffer[adc_net_buff_cnt>>10]=0;
		}
	} 
else if(!adc_ch_net)
	{
	adc_buff[adc_ch][adc_ch_cnt]=(long)adc_result;
	
	if((adc_ch_cnt&0x03)==0)
		{
		long temp_L;
		char i;
		temp_L=0;
		for(i=0;i<16;i++)
			{
			temp_L+=adc_buff[adc_ch][i];
			}
		adc_buff_[adc_ch]= (short)(temp_L>>4);

		//adc_buff_[3]=346;
		}
	if(++adc_ch>=MAX_ADC_CHANNEL) 
		{
		adc_ch=0;
		adc_ch_cnt++;
		if(adc_ch_cnt>=16)adc_ch_cnt=0;
		}
	}
//adc_buff[adc_ch][adc_ch_cnt]=ADC_RDATA(ADC0);

//adc_special_function_config(ADC0, ADC_SCAN_MODE,ENABLE);
//adc_external_trigger_source_config(ADC0, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE);
/*if(++adc_ch>=MAX_ADC_CHANNEL)
	{
	adc_ch=0;
	if(++adc_ch_cnt>=16)adc_ch_cnt=0;
	}
	
if((adc_ch_cnt&0x03)==0)
	{
	long temp_L;
	char i;
	temp_L=0;
	for(i=0;i<16;i++)
		{
		temp_L+=adc_buff[adc_ch][i];
		}
	adc_buff_[adc_ch]= (short)(temp_L>>4);

		//adc_buff_[3]=346;
		
	}*/
adc_regular_channel_config(ADC0, 0, INTERNAL_MUX_CONTROL_FOR_A_ADC_CHANNEL[adc_ch], ADC_SAMPLETIME_239POINT5);

if(!(EXTERNAL_MUX_CONTROL_FOR_A_ADC_CHANNEL[adc_ch]&(1<<0)))	gpio_bit_write(GPIOE, GPIO_PIN_4, RESET);
else 												gpio_bit_write(GPIOE, GPIO_PIN_4, SET);
if(!(EXTERNAL_MUX_CONTROL_FOR_A_ADC_CHANNEL[adc_ch]&(1<<1)))	gpio_bit_write(GPIOE, GPIO_PIN_5, RESET);
else 												gpio_bit_write(GPIOE, GPIO_PIN_5, SET);
if(!(EXTERNAL_MUX_CONTROL_FOR_A_ADC_CHANNEL[adc_ch]&(1<<2)))	gpio_bit_write(GPIOE, GPIO_PIN_6, RESET);
else 												gpio_bit_write(GPIOE, GPIO_PIN_6, SET);

adc_software_trigger_enable(ADC0, ADC_REGULAR_CHANNEL);
}

//-----------------------------------------------
//Инициализация U(S)ARTа первого порта RS485
void modbus_uart_init(uint32_t baudrate)
{
rcu_periph_clock_enable(RCU_GPIOE);
rcu_periph_clock_enable(RCU_UART6);

gpio_init(GPIOE, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);		//TX
gpio_init(GPIOE, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_7);	//RX
gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_15);		//OE

usart_deinit(UART6);
usart_baudrate_set(UART6, baudrate);
usart_word_length_set(UART6, USART_WL_8BIT);
usart_stop_bit_set(UART6, USART_STB_1BIT);
usart_parity_config(UART6, USART_PM_NONE);
usart_hardware_flow_rts_config(UART6, USART_RTS_DISABLE);
usart_hardware_flow_cts_config(UART6, USART_CTS_DISABLE);
usart_receive_config(UART6, USART_RECEIVE_ENABLE);
usart_transmit_config(UART6, USART_TRANSMIT_ENABLE);
usart_enable(UART6);

usart_interrupt_enable(UART6, USART_INT_RBNE);
usart_interrupt_enable(UART6, USART_INT_TBE);
usart_interrupt_enable(UART6, USART_INT_TC);

//gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
nvic_irq_enable(UART6_IRQn, 0, 0);
}

//-----------------------------------------------
//обработчик прерывания UART6 MODBUS
void UART6_IRQHandler(void)
{
Modbus_IRQHandler();
}

//-----------------------------------------------
//обработчик прерывания USARTа MODBUS
void Modbus_IRQHandler(void)
{
modbus_plazma1++;
if(RESET != usart_interrupt_flag_get(UART6, USART_INT_FLAG_RBNE))
	{
	usart_interrupt_flag_clear(UART6, USART_INT_FLAG_RBNE);
        /* read one byte from the receive data register */
	if(!modbus_recive_disable)
		{
		modbus_rx_buffer[modbus_rx_counter++] = (uint8_t)usart_data_receive(UART6);
		modbus_timeout_init();
		}

///        if(rx_counter >= nbr_data_to_read)
 ///       {
            /* disable the USART0 receive interrupt */
 ///           
 //       }
	//usart_interrupt_disable(USART0, USART_INT_RBNE);
	}
       
if(RESET != usart_interrupt_flag_get(UART6, USART_INT_FLAG_TBE))
	{
	//usart_interrupt_flag_clear(UART6, USART_INT_FLAG_TBE);
	
	if(modbus_big_frame_tx_head_cnt)		//Передача больших посылок из буферов в оперативной памяти - заголовок
		{
		gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
		modbus_recive_disable=1;
		usart_data_transmit(UART6, *modbus_big_frame_tx_head_adr++);
		modbus_big_frame_tx_head_cnt--;
		}
	else if(modbus_big_frame_tx_body_cnt)		//Передача больших посылок из буферов в оперативной памяти - тело
		{
		int ptr_;
		gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
		modbus_recive_disable=1;
		ptr_=*((int*)modbus_big_frame_tx_body_adr++);
		usart_data_transmit(UART6, *(unsigned char*)ptr_);
		modbus_big_frame_tx_body_adr++;
		modbus_big_frame_tx_body_adr++;
		modbus_big_frame_tx_body_adr++;
		modbus_big_frame_tx_body_cnt--;
		}
	else if(modbus_big_frame_tx_crc_cnt)		//Передача больших посылок из буферов в оперативной памяти - CRC
		{
		gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
		modbus_recive_disable=1;
		usart_data_transmit(UART6, *modbus_big_frame_tx_crc_adr++);
		modbus_big_frame_tx_crc_cnt--;
		}	
     else if(modbus_tx_wr_index!=modbus_tx_rd_index)  
		{
		gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
		usart_data_transmit(UART6, modbus_tx_buffer[modbus_tx_rd_index++]);
		modbus_recive_disable=1;
		if (modbus_tx_rd_index >= MODBUS_TX_BUFFER_SIZE) modbus_tx_rd_index=0;
		}
	else 
		{
		usart_interrupt_disable(UART6, USART_INT_TBE);
		modbus_tx_restart=1;
		}
		
	if(modbus_tx_counter)modbus_tx_counter--;
	//
	}
	
if(RESET != usart_interrupt_flag_get(UART6, USART_INT_FLAG_TC))
	{
	modbus_plazma2++;
     if(		(modbus_tx_wr_index==modbus_tx_rd_index) 
		&& 	(!modbus_big_frame_tx_head_cnt)
		&& 	(!modbus_big_frame_tx_body_cnt)
		&& 	(!modbus_big_frame_tx_crc_cnt)) 
		{
		gpio_bit_write(GPIOE, GPIO_PIN_15, RESET);
		modbus_tx_wr_index=0;
		modbus_tx_rd_index=0;
		modbus_tx_counter=0;
		modbus_recive_disable=0;
		}
	usart_interrupt_flag_clear(UART6, USART_INT_FLAG_TC);
	}	
}

//-----------------------------------------------
//Передача байта в MODBUS
void modbus_putchar(char byte)
{
while (modbus_tx_counter >= MODBUS_TX_BUFFER_SIZE);

modbus_tx_buffer[modbus_tx_wr_index]=byte;
modbus_recive_disable=1;
if (++modbus_tx_wr_index == MODBUS_TX_BUFFER_SIZE) modbus_tx_wr_index=0;

if(modbus_tx_restart)
	{
	modbus_tx_restart=0;
	gpio_bit_write(GPIOE, GPIO_PIN_15, SET);	//Управление передачей
	usart_interrupt_enable(UART6, USART_INT_TBE);
	}

/*if (modbus_tx_counter || (!usart_flag_get(UART6,USART_FLAG_TBE)))
	{
	modbus_tx_buffer[modbus_tx_wr_index++]=byte;
	
	++modbus_tx_counter;
	}
else 
	{
	
	usart_data_transmit(UART6, byte);
	modbus_recive_disable=1;
	
	}*/
}

//-----------------------------------------------
//Передача в MODBUS большой посылки из внешнего буфера (напрямую, не через внутренний буфер модбаса
void modbus_transmit_big_frame (unsigned char adr, unsigned char func, unsigned char **ptr, unsigned char len)
{
unsigned short crc = 0xFFFF;
short pos;
short i;
short word;

modbus_big_frame_tx_head[0]=adr;
modbus_big_frame_tx_head[1]=func;
if((func==3)||(func==4)) 
	{
	modbus_big_frame_tx_head[2]=len;
	modbus_big_frame_tx_head_cnt=3;
	modbus_big_frame_tx_head_adr=modbus_big_frame_tx_head;
	modbus_big_frame_tx_crc_cnt=2;
	modbus_big_frame_tx_crc_adr=modbus_big_frame_tx_crc;
	}
modbus_big_frame_tx_body_cnt=len;
	
modbus_big_frame_tx_body_adr=/*(unsigned char*)*/ (int)ptr;


for (pos = 0; pos < modbus_big_frame_tx_head_cnt; pos++)
  	{
    	crc ^= (unsigned short)modbus_big_frame_tx_head[pos];          // XOR byte into least sig. byte of crc

    	for ( i = 8; i != 0; i--) 
		{    // Loop over each bit
      	if ((crc & 0x0001) != 0) 
			{      // If the LSB is set
        		crc >>= 1;                    // Shift right and XOR 0xA001
        		crc ^= 0xA001;
      		}
      	else  crc >>= 1;                    // Just shift right
    		}
  	}
for (pos = 0; pos < len; pos++)
  	{
	word=**ptr++;
    	crc ^= (unsigned short)word;          // XOR byte into least sig. byte of crc

    	for ( i = 8; i != 0; i--) 
		{    // Loop over each bit
      	if ((crc & 0x0001) != 0) 
			{      // If the LSB is set
        		crc >>= 1;                    // Shift right and XOR 0xA001
        		crc ^= 0xA001;
      		}
      	else  crc >>= 1;                    // Just shift right
    		}
  	}	

*((unsigned short*)&modbus_big_frame_tx_crc)=crc;

modbus_tx_restart=0;
gpio_bit_write(GPIOE, GPIO_PIN_15, SET);	//Управление передачей
usart_interrupt_enable(UART6, USART_INT_TBE);  
}


//End
