#ifndef TOOLS_H_
#define TOOLS_H_

#include <linux/netfilter.h>
#include <linux/ip.h>
#include <linux/udp.h>
#include <linux/tcp.h>

char * strtolower(char * pString);
char * strtoupper(char * pString);
char * stripWhitespaces (char * pString, bool pNewlinestoo);
unsigned short in_cksum(unsigned short *addr, int len);
__u16 udp_sum_calc(__u16 len_udp, __u16 src_addr[],__u16 dest_addr[], bool padding, __u16 buff[]);

#endif /*TOOLS_H_*/
