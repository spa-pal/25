#include "global_include.h"

//#include "gd32f20x.h"
//#include "main.h"
//#include "mcu_depend_things.h"
//#include "systick.h"
//#include "uart6.h"

//#include "can0.h"

char rel_gpio_plazma;

//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//Внутренняя шина CAN
//-----------------------------------------------
//Инициализация внутренней шины CAN
void intern_bus_can_init(void)
{
can0_init();
}

//-----------------------------------------------
//Прием пришедших данных в прерывании
void intern_bus_can_indata_copy(char *ptr)
{
mem_copy(intern_bus_can_rxbuff,ptr,8);
bINTERN_BUS_CAN_IN=1;
}



//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//CAN0
//-----------------------------------------------
//Прием пришедших данных в прерывании
//#define can0_indata_copy	intern_bus_can_indata_copy


//-----------------------------------------------
//Передача 8-байтовой посылки по внутренней шины CAN
void intern_bus_can_transmit(char dat0,char dat1,char dat2,char dat3,char dat4,char dat5,char dat6,char dat7)
{
can0_out(dat0, dat1, dat2, dat3, dat4, dat5, dat6, dat7);
}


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
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//UART6

//-----------------------------------------------
//Обработка пришедшего байта
void uart6_incoming_byte_hndl(void)
{
if(!modbus_recive_disable)
	{
	modbus_rx_buffer[modbus_rx_buffer_ptr++] = (uint8_t)usart_data_receive(UART6);
	modbus_timeout_init();
	modbus_plazma3	++;
	}
}

//-----------------------------------------------
//Отправка на передачу следующего байта 
char uart6_next_byte_transmit(void)
{
if(modbus_tx_counter)modbus_tx_counter--;

if(modbus_big_frame_tx_head_cnt)		//Передача больших посылок из буферов в оперативной памяти - заголовок
	{
	gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
	modbus_recive_disable=1;
	usart_data_transmit(UART6, *modbus_big_frame_tx_head_adr++);
	modbus_big_frame_tx_head_cnt--;
	}
else if(modbus_big_frame_tx_body_cnt)		//Передача больших посылок из буферов в оперативной памяти - тело
	{
	gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
	modbus_recive_disable=1;
	usart_data_transmit(UART6, **modbus_big_frame_tx_body_adr++);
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
	return 0;
	}
return 1;	
}

//-----------------------------------------------
//Проверка наличия байт в очереди на передачу для 
//остановки передачи в случае отсутствия 
void uart6_last_byte_transmitted_check(void)
{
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
}


//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//Канал RS485-1

//#define rs485_I_init uart6_init

//-----------------------------------------------
//Инициализация U(S)ARTа первого порта RS485
/*void modbus_uart_init(uint32_t baudrate)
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
}*/

//-----------------------------------------------
//обработчик прерывания UART6 MODBUS
//void UART6_IRQHandler(void)
//{
//Modbus_IRQHandler();
//}




//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//Канал RS485-2

//#define rs485_II_init uart3_init




//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//MODBUS

//-----------------------------------------------
//Включение передачи по MODBUS
void modbus_transmit_enable(void)
{
modbus_tx_restart=0;
gpio_bit_write(GPIOE, GPIO_PIN_15, SET);	//Управление передачей
usart_interrupt_enable(UART6, USART_INT_TBE);  
}



//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//Управление реле

//-----------------------------------------------
//Настройка GPIO всех реле
void REL_turn_gpio(void)
{
rcu_periph_clock_enable(RCU_GPIOE);
rcu_periph_clock_enable(RCU_GPIOD);
gpio_init(GPIOE, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14);
gpio_init(GPIOD, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4 | GPIO_PIN_7);		
}

//-----------------------------------------------
//Реле 1 под ток
void REL1_turn_ON(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_9, RESET);
rel_gpio_plazma|=(1<<0);
}

//-----------------------------------------------
//Реле 1 обесточить
void REL1_turn_OFF(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_9, SET);
}

//-----------------------------------------------
//Реле 2 под ток
void REL2_turn_ON(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_10, RESET);
rel_gpio_plazma|=(1<<1);
}

//-----------------------------------------------
//Реле 2 обесточить
void REL2_turn_OFF(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_10, SET);
}

//-----------------------------------------------
//Реле 3 под ток
void REL3_turn_ON(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_11, RESET);
rel_gpio_plazma|=(1<<2);
}

//-----------------------------------------------
//Реле 3 обесточить
void REL3_turn_OFF(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_11, SET);
}

//-----------------------------------------------
//Реле 4 под ток
void REL4_turn_ON(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_12, RESET);
rel_gpio_plazma|=(1<<3);
}

//-----------------------------------------------
//Реле 4 обесточить
void REL4_turn_OFF(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_12, SET);
}

//-----------------------------------------------
//Реле 5 под ток
void REL5_turn_ON(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_13, RESET);
rel_gpio_plazma|=(1<<4);
}

//-----------------------------------------------
//Реле 5 обесточить
void REL5_turn_OFF(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_13, SET);
}

//-----------------------------------------------
//Реле 6 под ток
void REL6_turn_ON(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_14, RESET);
rel_gpio_plazma|=(1<<5);
}

//-----------------------------------------------
//Реле 6 обесточить
void REL6_turn_OFF(void)
{
gpio_bit_write(GPIOE, GPIO_PIN_14, SET);
rel_gpio_plazma&=~(1<<6);
}

//-----------------------------------------------
//Реле 7 под ток
void REL7_turn_ON(void)
{
gpio_bit_write(GPIOD, GPIO_PIN_4, RESET);
rel_gpio_plazma|=(1<<6);	
}

//-----------------------------------------------
//Реле 7 обесточить
void REL7_turn_OFF(void)
{
gpio_bit_write(GPIOD, GPIO_PIN_4, SET);
rel_gpio_plazma&=~(1<<6);
}

//-----------------------------------------------
//Реле самокалибровки под ток
void RELSMKLBR_turn_ON(void)
{
gpio_bit_write(GPIOD, GPIO_PIN_7, RESET);
rel_gpio_plazma|=(1<<7);
}

//-----------------------------------------------
//Реле самокалибровки обесточить
void RELSMKLBR_turn_OFF(void)
{
gpio_bit_write(GPIOD, GPIO_PIN_7, SET);
rel_gpio_plazma&=~(1<<7);
}

//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//-----------------------------------------------
//Управление бипером

//-----------------------------------------------
//Настройка GPIO бипера
void init_beep_pin(void)
{
rcu_periph_clock_enable(RCU_GPIOC);
gpio_init(GPIOC, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13);
}

//-----------------------------------------------
//Установка GPIO бипера
void set_beep_pin(void)
{
gpio_bit_write(GPIOC, GPIO_PIN_13, SET);
}

//-----------------------------------------------
//Установка GPIO бипера
void reset_beep_pin(void)
{
gpio_bit_write(GPIOC, GPIO_PIN_13, RESET);
}

//End
