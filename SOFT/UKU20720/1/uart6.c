#include "gd32f20x.h"
#include "uart6.h"
#include "cmd.h"
#include "mcu_depend_things.h"
#include	"modbus.h"

unsigned char uart6_tx_counter;		//Количество переданных байт от начала посылки
char uart6_tx_buffer[UART6_TX_BUFFER_SIZE];	//Передающий FIFO
unsigned char uart6_tx_wr_index;		//Указатель записи в передающий буфер
unsigned char uart6_tx_rd_index;		//Указатель чтения из передающего буфера
unsigned char uart6_recive_disable;	//Флажок запрета приема при передаче
unsigned char uart6_tx_restart;		//флажок запертости передачи по прерыванию

//-----------------------------------------------
//Инициализация UART6 
void uart6_init(uint32_t baudrate)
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
//Передача байта в UART6
void putchar_uart6(char byte)
{
while (uart6_tx_counter >= UART6_TX_BUFFER_SIZE);

uart6_tx_buffer[uart6_tx_wr_index]=byte;
uart6_recive_disable=1;
if (++uart6_tx_wr_index == UART6_TX_BUFFER_SIZE) uart6_tx_wr_index=0;

if(uart6_tx_restart)
	{
	uart6_tx_restart=0;
	gpio_bit_write(GPIOE, GPIO_PIN_15, SET);	//Управление передачей
	usart_interrupt_enable(UART6, USART_INT_TBE);
	}


}

//-----------------------------------------------
void uart6_out_ (char num,char data0,char data1,char data2,char data3,char data4,char data5)
{                
char i,t=0;
char UOB[10];

UOB[0]=data0;
UOB[1]=data1;
UOB[2]=data2;
UOB[3]=data3;
UOB[4]=data4;
UOB[5]=data5;

for(i=0;i<num;i++)
	{
	putchar_uart6(UOB[i]);
	t^=UOB[i];
	}
t^=num;	
putchar_uart6(num);
putchar_uart6(t);
putchar_uart6(END); 
}

//-----------------------------------------------
//обработчик прерывания UART6
void UART6_IRQHandler(void)
{
if(RESET != usart_interrupt_flag_get(UART6, USART_INT_FLAG_RBNE))
	{
	usart_interrupt_flag_clear(UART6, USART_INT_FLAG_RBNE);

	uart6_incoming_byte_hndl();
	
	}
       
if(RESET != usart_interrupt_flag_get(UART6, USART_INT_FLAG_TBE))
	{
	if(!uart6_next_byte_transmit())
		{
		usart_interrupt_disable(UART6, USART_INT_TBE);
		}
	}
	
if(RESET != usart_interrupt_flag_get(UART6, USART_INT_FLAG_TC))
	{
	usart_interrupt_flag_clear(UART6, USART_INT_FLAG_TC);
	uart6_last_byte_transmitted_check();	
	
	}	
}

//END
