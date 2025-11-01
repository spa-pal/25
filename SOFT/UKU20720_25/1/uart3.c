#include "gd32f20x.h"
#include "uart3.h"
#include "cmd.h"

unsigned char uart3_tx_counter;		//Количество переданных байт от начала посылки
char uart3_tx_buffer[UART3_TX_BUFFER_SIZE];	//Передающий FIFO
unsigned char uart3_tx_wr_index;		//Указатель записи в передающий буфер
unsigned char uart3_tx_rd_index;		//Указатель чтения из передающего буфера
unsigned char uart3_recive_disable;	//Флажок запрета приема при передаче
unsigned char uart3_tx_restart;		//флажок запертости передачи по прерыванию

//-----------------------------------------------
//Инициализация UART3 
void uart3_init(uint32_t baudrate)
{
rcu_periph_clock_enable(RCU_GPIOC);
rcu_periph_clock_enable(RCU_GPIOB);
rcu_periph_clock_enable(RCU_UART3);

gpio_init(GPIOC, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);		//TX
gpio_init(GPIOC, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_11);	//RX
gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);		//OE

usart_deinit(UART3);
usart_baudrate_set(UART3, baudrate);
usart_word_length_set(UART3, USART_WL_8BIT);
usart_stop_bit_set(UART3, USART_STB_1BIT);
usart_parity_config(UART3, USART_PM_NONE);
usart_hardware_flow_rts_config(UART3, USART_RTS_DISABLE);
usart_hardware_flow_cts_config(UART3, USART_CTS_DISABLE);
usart_receive_config(UART3, USART_RECEIVE_ENABLE);
usart_transmit_config(UART3, USART_TRANSMIT_ENABLE);
usart_enable(UART3);

usart_interrupt_enable(UART3, USART_INT_RBNE);
usart_interrupt_enable(UART3, USART_INT_TBE);
usart_interrupt_enable(UART3, USART_INT_TC);

//gpio_bit_write(GPIOE, GPIO_PIN_15, SET);
nvic_irq_enable(UART3_IRQn, 0, 0);
}

//-----------------------------------------------
//Передача байта в UART3
void putchar_uart3(char byte)
{
while (uart3_tx_counter >= UART3_TX_BUFFER_SIZE);

uart3_tx_buffer[uart3_tx_wr_index]=byte;
uart3_recive_disable=1;
if (++uart3_tx_wr_index == UART3_TX_BUFFER_SIZE) uart3_tx_wr_index=0;

if(uart3_tx_restart)
	{
	uart3_tx_restart=0;
	gpio_bit_write(GPIOB, GPIO_PIN_10, SET);	//Управление передачей
	usart_interrupt_enable(UART3, USART_INT_TBE);
	}
}

//-----------------------------------------------
void uart3_out (char num,char data0,char data1,char data2,char data3,char data4,char data5)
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
	putchar_uart3(UOB[i]);
	t^=UOB[i];
	}
t^=num;	
putchar_uart3(num);
putchar_uart3(t);
putchar_uart3(END); 

 	
}

//END
