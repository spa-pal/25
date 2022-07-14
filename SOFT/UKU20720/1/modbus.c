
//#include "snmp_data_file.h" 
#include "stdint.h"
#include "mcu_depend_things.h"
#include "modbus.h"
#include "stdint.h"
#include "main.h"
//#include "control.h"
//#include <string.h>

//#include "eeprom_map.h"
//#include "rtl.h"
//#include "modbus_tcp.h"
//#include "25lc640.h"
//#include "sc16is7xx.h"
//#include "uart0.h"
//#include "avar_hndl.h"
//#include "curr_version.h"

#define MODBUS_RTU_PROT	0

extern int  mem_copy (void *dp, void *sp, int len);

unsigned char modbus_buf[20];
short modbus_crc16;
char modbus_timeout_cnt;
char modbus_timeout_cnt_calculated;
char bMODBUS_TIMEOUT;
char bMODBUS_EOF;
unsigned char modbus_rx_buffer[30];	//Буфер, куда складывает принимаемые даннные обработчик прерывания по приему УАРТа 
unsigned char modbus_an_buffer[30];    	//Буфер, куда они потом копируются для анализа
unsigned char modbus_rx_buffer_ptr;	//Указатель на текущую позицию принимающего буфера
unsigned char modbus_rx_counter;		//Количество принятых байт, используется при анализе целостности посылки и при расшифровке
unsigned char modbus_tx_counter;		//Количество переданных байт от начала посылки
unsigned char modbus_tx_wr_index;		//Указатель записи в передающий буфер
unsigned char modbus_tx_rd_index;		//Указатель чтения из передающего буфера
unsigned char modbus_recive_disable;	//Флажок запрета приема при передаче
unsigned char modbus_tx_restart;		//флажок запертости передачи по прерыванию
unsigned char* reg_func4[2000];
unsigned short modbus_big_frame_tx_body_cnt;
/*unsigned char**/ int modbus_big_frame_tx_body_adr;
unsigned char modbus_big_frame_tx_head_cnt;
unsigned char* modbus_big_frame_tx_head_adr;
unsigned char modbus_big_frame_tx_crc_cnt;
unsigned char* modbus_big_frame_tx_crc_adr;
unsigned char modbus_big_frame_tx_head[10];
unsigned char modbus_big_frame_tx_crc[2];


short modbus_plazma;				//Отладка
short modbus_plazma1;				//Отладка
short modbus_plazma2;				//Отладка
short modbus_plazma3;				//Отладка
short modbus_plazma_p;				//Отладка
short modbus_plazma_pp;				//Отладка
char modbus_plazma_buff[10]= 	{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
short modbus_big_buffer[1000];

unsigned short modbus_rx_arg0;		//встроенный в посылку первый аргумент
unsigned short modbus_rx_arg1;		//встроенный в посылку второй аргумент
unsigned short modbus_rx_arg2;		//встроенный в посылку третий аргумент
unsigned short modbus_rx_arg3;		//встроенный в посылку четвертый аргумент

char modbus_tx_buffer[MODBUS_TX_BUFFER_SIZE];

//o_16   Все удалить, кроме функции CRC16_2
//-----------------------------------------------
unsigned short CRC16_2(char* buf, short len)
{
unsigned short crc = 0xFFFF;
short pos;
short i;

for (pos = 0; pos < len; pos++)
  	{
    	crc ^= (unsigned short)buf[pos];          // XOR byte into least sig. byte of crc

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
  // Note, this number has low and high bytes swapped, so use it accordingly (or swap bytes)
return crc;
}

//-----------------------------------------------
//Инициализация модбас
void modbus_init(uint32_t baud)
{
if(baud<=2400U) 		modbus_timeout_cnt_calculated = 7;
else if(baud<=4800U) 	modbus_timeout_cnt_calculated = 4;
else if(baud<=9600U) 	modbus_timeout_cnt_calculated = 3;
else  				modbus_timeout_cnt_calculated = 2;

modbus_uart_init(baud);

}

//-----------------------------------------------
//Инициализация таймаута для определения конца фразы.
//Вызывается прерыванием по приходу байта
//Инициализирующее значение зависит от битрейта и вычисляется при 
//инициализации модбаса
void modbus_timeout_init(void)
{
modbus_timeout_cnt=modbus_timeout_cnt_calculated;
}

//-----------------------------------------------
//Подпрограмма определения конца фразы по таймауту
//Должна работать каждую мС(1000Гц)
void modbus_timeout_decrement(void)
{
if(modbus_timeout_cnt)
	{
	modbus_timeout_cnt--;
	if(modbus_timeout_cnt==0)
		{
		bMODBUS_EOF=1;
		modbus_plazma3++;
		}
	}
}

//-----------------------------------------------
//Передача в MODBUS посылки из внешнего буфера
void modbus_transmit_frame (char *ptr, char len)
{
char i;

modbus_plazma++;
	
for (i=0;i<len;i++)
	{
	modbus_putchar(ptr[i]);
	}   
}




//End

