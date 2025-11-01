#include <stdint.h>

#define UART3_TX_BUFFER_SIZE	32

extern unsigned char uart3_tx_counter;		//Количество переданных байт от начала посылки
extern char uart3_tx_buffer[UART3_TX_BUFFER_SIZE];	//Передающий FIFO		//Передающий FIFO
extern unsigned char uart3_tx_wr_index;		//Указатель записи в передающий буфер
extern unsigned char uart3_tx_rd_index;		//Указатель чтения из передающего буфера
extern unsigned char uart3_recive_disable;	//Флажок запрета приема при передаче
extern unsigned char uart3_tx_restart;		//флажок запертости передачи по прерыванию


//-----------------------------------------------
//Инициализация UART3 
void uart3_init(uint32_t baudrate);
//-----------------------------------------------
//Передача байта в UART3
void putchar_uart3(char byte);
//-----------------------------------------------
void uart3_out (char num,char data0,char data1,char data2,char data3,char data4,char data5);

//END
