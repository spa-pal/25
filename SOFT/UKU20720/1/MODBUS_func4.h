extern unsigned short bat_hndl_zvu_Q0_mb, bat_hndl_zvu_Q1_mb;
extern unsigned char sp_ch_stat_mb, spcVZ_mb;
extern unsigned short avar_stat_mb, cntrl_stat_old_mb;
extern signed short t_ext0_mb, t_ext1_mb, t_ext2_mb;
extern unsigned char sk1_stat_mb, sk2_stat_mb, sk3_stat_mb, sk4_stat_mb;
extern unsigned short ips_bat0_av_stat, ips_bat1_av_stat;
extern unsigned char no_rki_mb, u_rki_mb;
extern unsigned char *const reg_func4 [];

void wr_reg_func4(void);
//количество байт в массиве, включая нулевой байт:= (максимальный номер регистра+1)*2
#define MODBUS_FUNC_4_LENGTH 624UL 
