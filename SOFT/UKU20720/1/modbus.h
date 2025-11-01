#define MODBUS_TX_BUFFER_SIZE	32


extern unsigned char modbus_buf[20];
extern short modbus_crc16;
extern char modbus_timeout_cnt;
extern char bMODBUS_TIMEOUT;
extern char bMODBUS_EOF;
extern unsigned char modbus_rx_buffer[30];	//Буфер, куда складывает принимаемые даннные обработчик прерывания по приему УАРТа
extern unsigned char modbus_an_buffer[30];	//Буфер, куда они потом копируются для анализа
extern unsigned char modbus_rx_buffer_ptr;	//Указатель на текущую позицию принимающего буфера
extern unsigned char modbus_rx_counter;		//Количество принятых байт, используется при анализе целостности посылки и при расшифровке
extern unsigned char modbus_tx_counter;		//Количество переданных байт от начала посылки
extern unsigned char modbus_tx_restart;		//флажок запертости передачи по прерыванию
extern unsigned short modbus_big_frame_tx_body_cnt;
extern unsigned char **modbus_big_frame_tx_body_adr;
extern unsigned char modbus_big_frame_tx_head_cnt;
extern unsigned char* modbus_big_frame_tx_head_adr;
extern unsigned char modbus_big_frame_tx_crc_cnt;
extern unsigned char* modbus_big_frame_tx_crc_adr;
extern unsigned char modbus_big_frame_tx_head[10];
extern unsigned char modbus_big_frame_tx_crc[2];


extern short modbus_plazma;				//Отладка
extern short modbus_plazma1;				//Отладка
extern short modbus_plazma2;				//Отладка
extern short modbus_plazma3;				//Отладка
extern char modbus_plazma_buff[10];
extern short modbus_big_buffer[1000];



extern unsigned short modbus_rx_arg0;		//встроенный в посылку первый аргумент
extern unsigned short modbus_rx_arg1;		//встроенный в посылку второй аргумент
extern unsigned short modbus_rx_arg2;		//встроенный в посылку третий аргумент
extern unsigned short modbus_rx_arg3;		//встроенный в посылку четвертый аргумент
extern unsigned char modbus_tx_wr_index;	//Указатель записи в передающий буфер
extern unsigned char modbus_tx_rd_index;	//Указатель чтения из передающего буфера
extern unsigned char modbus_recive_disable;	//Флажок запрета приема при передаче

extern char modbus_tx_buffer[MODBUS_TX_BUFFER_SIZE];

//extern char modbus_registers[200];

//-----------------------------------------------
//Передача байта в MODBUS
void putchar_modbus(char byte);
//-----------------------------------------------
//Инициализация модбас
void modbus_init(uint32_t baud);
//-----------------------------------------------
unsigned short CRC16_2(char* buf, short len);


//-----------------------------------------------
//Инициализация таймаута для определения конца фразы.
//Вызывается прерыванием по приходу байта
//Инициализирующее значение зависит от битрейта и вычисляется при 
//инициализации модбаса
void modbus_timeout_init(void);
//-----------------------------------------------
//Подпрограмма определения конца фразы по таймауту
//Должна работать каждую мС(1000Гц)
void modbus_timeout_decrement(void);

//-----------------------------------------------
//Передача в MODBUS посылки из внешнего буфера
void modbus_transmit_frame (char *ptr, char len);

//-----------------------------------------------
//обработка пришедших посылок
void modbus_in(void);
//-----------------------------------------------
//Передача в MODBUS большой посылки из внешнего буфера (напрямую, не через внутренний буфер модбаса
void modbus_transmit_big_frame (unsigned char adr, unsigned char func, unsigned char* const *ptr, unsigned char len);


