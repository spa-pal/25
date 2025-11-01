#include "MODBUS_func3.h"
#include "MODBUS_func4.h"

#include "snmp_data_file.h" 
#include "stdio.h"
#include "mcu_depend_things.h"
#include "modbus.h"
#include "stdint.h"
#include "main.h"
#include "control.h"
#include <string.h>

#include "eeprom_map.h"
#include "rtl.h"
//#include "modbus_tcp.h"
#include "25lc640.h"
//#include "sc16is7xx.h"
//#include "uart0.h"
#include "avar_hndl.h"
#include "curr_version.h"

#define MODBUS_RTU_PROT	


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


unsigned short modbus_big_frame_tx_body_cnt;
unsigned char **modbus_big_frame_tx_body_adr;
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


//-----------------------------------------------
//Передача байта в MODBUS
void putchar_modbus(char byte)
{
while (modbus_tx_counter >= MODBUS_TX_BUFFER_SIZE);

modbus_tx_buffer[modbus_tx_wr_index]=byte;
modbus_recive_disable=1;
if (++modbus_tx_wr_index == MODBUS_TX_BUFFER_SIZE) modbus_tx_wr_index=0;

if(modbus_tx_restart)
	{
	modbus_transmit_enable();
	}

}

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
//		modbus_plazma3++;
		}
	}
}

//-----------------------------------------------
//Передача в MODBUS посылки из внешнего буфера
void modbus_transmit_frame (char *ptr, char len)
{
char i;

//modbus_plazma++;
	
for (i=0;i<len;i++)
	{
	putchar_modbus(ptr[i]);
	}   
}

//-----------------------------------------------
//Передача в MODBUS большой посылки из внешнего буфера (напрямую, не через внутренний буфер модбаса
void modbus_transmit_big_frame (unsigned char adr, unsigned char func, unsigned char* const *ptr, unsigned char len)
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
	
modbus_big_frame_tx_body_adr=(unsigned char**)ptr;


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


modbus_transmit_enable();
}

//-----------------------------------------------
void modbus_in(void)
{
short crc16_calculated;		//вычисляемая из принятых данных CRC
short crc16_incapsulated;	//встроеннная в посылку CRC
//unsigned short modbus_rx_arg0;		//встроенный в посылку первый аргумент
//unsigned short modbus_rx_arg1;		//встроенный в посылку второй аргумент
//unsigned short modbus_rx_arg2;		//встроенный в посылку третий аргумент
//unsigned short modbus_rx_arg3;		//встроенный в посылку четвертый аргумент
unsigned char modbus_func;			//встроенный в посылку код функции
//char i_cnt, j_cnt; //o_2
char i;

modbus_plazma2++;

memcpy(modbus_an_buffer,modbus_rx_buffer,modbus_rx_buffer_ptr);
modbus_rx_counter=modbus_rx_buffer_ptr;
modbus_rx_buffer_ptr=0;
bMODBUS_TIMEOUT=0;
	
crc16_calculated  = CRC16_2((char*)modbus_an_buffer, modbus_rx_counter-2);
crc16_incapsulated = *((short*)&modbus_an_buffer[modbus_rx_counter-2]);

//modbus_plazma1=modbus_rx_counter;
//modbus_plazma2=crc16_calculated;
//modbus_plazma3=crc16_incapsulated;

modbus_func=modbus_an_buffer[1];
modbus_rx_arg0=(((unsigned short)modbus_an_buffer[2])*((unsigned short)256))+((unsigned short)modbus_an_buffer[3]);
modbus_rx_arg1=(((unsigned short)modbus_an_buffer[4])*((unsigned short)256))+((unsigned short)modbus_an_buffer[5]);
//modbus_rx_arg2=(((unsigned short)modbus_an_buffer[6])*((unsigned short)256))+((unsigned short)modbus_an_buffer[7]);
//modbus_rx_arg3=(((unsigned short)modbus_an_buffer[8])*((unsigned short)256))+((unsigned short)modbus_an_buffer[9]);

//#define IPS_CURR_AVG_MODBUS_ADRESS	1


if(modbus_an_buffer[0]=='r')
	{
	pvlk=1;
	if(modbus_an_buffer[1]=='e')
		{
		pvlk=2;
		if(modbus_an_buffer[2]=='a')
			{
			pvlk=3;
			if(modbus_an_buffer[3]=='d')
				{
				pvlk=4;
				if(modbus_an_buffer[6]==crc_87(modbus_an_buffer,6))
					{
					pvlk=5;
					if(modbus_an_buffer[7]==crc_95(modbus_an_buffer,6))
						{
						pvlk=6;	

							{
							unsigned short ptr;
							unsigned long data1,data2;
							unsigned char temp_out[20];
							pvlk++;
							ptr=modbus_an_buffer[4]+(modbus_an_buffer[5]*256U);
							data1=lc640_read_long(ptr);
							data2=lc640_read_long(ptr+4);
							temp_out[0]='r';
							temp_out[1]='e';
							temp_out[2]='a';
							temp_out[3]='d';
							temp_out[4]=*((char*)&ptr);
							temp_out[5]=*(((char*)&ptr)+1);	
							temp_out[6]=*((char*)&data1);
							temp_out[7]=*(((char*)&data1)+1);		
							temp_out[8]=*(((char*)&data1)+2);	
							temp_out[9]=*(((char*)&data1)+3);		
							temp_out[10]=*((char*)&data2);
							temp_out[11]=*(((char*)&data2)+1);		
							temp_out[12]=*(((char*)&data2)+2);	
							temp_out[13]=*(((char*)&data2)+3);	
							temp_out[14]=crc_87(temp_out,14);	
							temp_out[15]=crc_95(temp_out,14);			
							
							temp_out[17]=0;
							for (i=0;i<16;i++)
								{
								putchar_modbus(temp_out[i]);
								temp_out[17]^=temp_out[i];
								}
							putchar_modbus(16);
							putchar_modbus(temp_out[17]^16);
							putchar_modbus(0x0a);
							}
						}
					}
				}
			} 
		}	 
	} 

if(modbus_an_buffer[0]=='w')
	{
//	pvlk=1;
	if(modbus_an_buffer[1]=='r')
		{
//		pvlk=2;
		if(modbus_an_buffer[2]=='i')
			{
//			pvlk=3;
			if(modbus_an_buffer[3]=='t')
				{
//				pvlk=4;
				if(modbus_an_buffer[4]=='e')
					{
//					pvlk=5;
					if(modbus_an_buffer[15]==crc_87(modbus_an_buffer,15))
						{
//						pvlk=6;
						if(modbus_an_buffer[16]==crc_95(modbus_an_buffer,15))

							{
							unsigned short ptr;
							unsigned long data1,data2;
							unsigned char temp_out[20];
//							pvlk=7;
							ptr=modbus_an_buffer[5]+(modbus_an_buffer[6]*256U);
							*((char*)&data1)=modbus_an_buffer[7];
							*(((char*)&data1)+1)=modbus_an_buffer[8];
							*(((char*)&data1)+2)=modbus_an_buffer[9];
							*(((char*)&data1)+3)=modbus_an_buffer[10];
							*((char*)&data2)=modbus_an_buffer[11];
							*(((char*)&data2)+1)=modbus_an_buffer[12];
							*(((char*)&data2)+2)=modbus_an_buffer[13];
							*(((char*)&data2)+3)=modbus_an_buffer[14];	
							lc640_write_long(ptr,data1);
							lc640_write_long(ptr+4,data2);
							
							//data1=lc640_read_long(ptr);
							//data2=lc640_read_long(ptr+4);
							temp_out[0]='w';
							temp_out[1]='r';
							temp_out[2]='i';
							temp_out[3]='t';
							temp_out[4]='e';
							temp_out[5]=*((char*)&ptr);
							temp_out[6]=*(((char*)&ptr)+1);	
						
							temp_out[7]=crc_87(temp_out,7);	
							temp_out[8]=crc_95(temp_out,7);			
							
							temp_out[10]=0;
							for (i=0;i<9;i++)
								{
								putchar_modbus(temp_out[i]);
								temp_out[10]^=temp_out[i];
								}
							putchar_modbus(9);
							putchar_modbus(temp_out[10]^9);
							putchar_modbus(0x0a);
							}
						}
					}
				}
		   	}
		}
	}

if(crc16_calculated==crc16_incapsulated)
	{
	ica_plazma[4]++;
	//o_12_s
/*	if(NUMENMV!=0 && modbus_func==1 && modbus_an_buffer[0]==enmv_modbus_adress[cnt_enmv_modbus_adress] && modbus_an_buffer[2]==8) {
			
				  for(i_cnt=0;i_cnt<8;i_cnt++) {
				  	for(j_cnt=0;j_cnt<8;j_cnt++){
					   snmp_enmv_data[i_cnt*8+j_cnt][cnt_enmv_modbus_adress]=(modbus_an_buffer[3+i_cnt]>>j_cnt)&0x01;
					}
					enmv_data[i_cnt][cnt_enmv_modbus_adress]=modbus_an_buffer[3+i_cnt];				   
				  }
				  enmv_on[cnt_enmv_modbus_adress]=0;
				  enmv_puts_en=1;
	} 
			
 	else*/ if(modbus_an_buffer[0]==MODBUS_ADRESS)	  //o_12_e
		{
		//modbus_modbus_adress_eq++;
		if(modbus_func==3)		//чтение произвольного кол-ва регистров хранения
			{
			wr_reg_func3();
			modbus_transmit_big_frame(MODBUS_ADRESS,modbus_func, &reg_func3[modbus_rx_arg0*2], modbus_rx_arg1*2);
			}

		if(modbus_func==4)		//чтение произвольного кол-ва регистров	входов
			{
			wr_reg_func4();
			modbus_transmit_big_frame(MODBUS_ADRESS,modbus_func, &reg_func4[modbus_rx_arg0*2], modbus_rx_arg1*2);
			}

		else if(modbus_func==6) 	//запись регистров хранения
			{
			}
		}
	}
}

//End

