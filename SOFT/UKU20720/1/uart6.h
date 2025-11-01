#include <stdint.h>

#define UART6_TX_BUFFER_SIZE	32

extern unsigned char uart6_tx_counter;		//Количество переданных байт от начала посылки
extern char uart6_tx_buffer[UART6_TX_BUFFER_SIZE];			//Передающий FIFO
extern unsigned char uart6_tx_wr_index;		//Указатель записи в передающий буфер
extern unsigned char uart6_tx_rd_index;		//Указатель чтения из передающего буфера
extern unsigned char uart6_recive_disable;	//Флажок запрета приема при передаче
extern unsigned char uart6_tx_restart;		//флажок запертости передачи по прерыванию


//-----------------------------------------------
//Инициализация UART6 
void modbus_uart_init(uint32_t baudrate);
//-----------------------------------------------
//Передача байта в UART6
void putchar_uart6(char byte);
//-----------------------------------------------
void uart6_out_ (char num,char data0,char data1,char data2,char data3,char data4,char data5);

//END
