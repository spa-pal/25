extern unsigned char NULL_0;
extern unsigned char mb_rtu_func;
extern unsigned long mb_rtu_start_adr;
extern unsigned char mb_rtu_num, mb_rtu_num_send;
extern unsigned short mb_data_1, mb_data_2, crc_f;

void analiz_func6(unsigned short mbadr, unsigned short mbdat);
char lc640_write_int(short ADR,short in);
void putchar_sc16is700(char out_byte);
void crc_calc_f( unsigned short data);
void eeprom_wr_rd (unsigned char arg);
void modbus_zapros_DI (void);

