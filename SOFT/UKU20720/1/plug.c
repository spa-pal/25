#include "plug.h"
#include "control.h"

enum_spc_stat spc_stat;
enum_vz1_stat vz1_stat=vz1sOFF, vz1_stat_old=vz1sOFF;
enum_vz2_stat vz2_stat=vz2sOFF, vz2_stat_old=vz2sOFF;
long vz1_up_cnt;
long vz2_up_cnt;
unsigned short vz_cnt_s,vz_cnt_s_,vz_cnt_h,vz_cnt_h_;
unsigned long ke_date[2];

//-----------------------------------------------
void snmp_trap_send(char* str, signed short in0, signed short in1, signed short in2)
{
}
