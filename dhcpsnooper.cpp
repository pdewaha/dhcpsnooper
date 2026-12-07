#include "dhcpsnooper.h"
#include "MAC.h"


#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <time.h>
#include <sys/time.h>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
using namespace std;

/*
dhcpsnooper::dhcpsnooper()
{
	newp					= NULL;
	oldp					= NULL;
	oldiphdr 				= NULL;
	newiphdr 				= NULL;	
	o82data.op 				= 82;
	o82data.len 			= 2*sizeof(struct suboption); 
	o82data.suboption1.op 	= 1;
	o82data.suboption1.len	= 8;
	o82data.suboption2.op 	= 2;
	o82data.suboption2.len 	= 8;
}

dhcpsnooper::~dhcpsnooper()
{
}

bool dhcpsnooper::handlePacket(__u8 * pData, int pOffset, int pLength)	{
	char * tmp [100];
	changes 	= false;
	
	oldp 		= pData;
	oldiphdr	= (struct iphdr*) oldp;
	oldiplen	= ntohs(oldiphdr->tot_len);	
	oldudphdr	= (struct udphdr *) (oldp + (oldiphdr->ihl << 2));
	oldudplen	= ntohs(oldudphdr->len);
	dhcp		= (dhcphdr *) &oldp[pOffset];
	dhcplen 	= pLength;
	
	#ifdef VERBOSE
		cout << "Handling DHCP Packet with length " << dhcplen  << " and OP-Type " << (int)dhcp->bootp.op << "\n";
	#endif
	
	if ((dhcp->bootp.htype!=BOOTP_HTYPE_ETHERNET) || (dhcp->bootp.hlen!=BOOTP_HLEN_ETHERNET))	{
		cout << "DHCP Packet seems not to be coming from an ethernet NIC, ignoring and passing it through\n";
	 return true;
	}

	// dhcp->bootp->giaddr  contains the address of the gateway, router.. maybe usefull for nettree search optimization
	
	sprintf((char*)&tmp, "%x:%x:%x:%x:%x:%x", dhcp->bootp.chaddr[0],dhcp->bootp.chaddr[1],dhcp->bootp.chaddr[2],dhcp->bootp.chaddr[3],dhcp->bootp.chaddr[4],dhcp->bootp.chaddr[5]);
	hwsource = new MAC((char*)&tmp);
	
	if (ntohl(dhcp->cookie)!=MAGICCOOKIE )	{
		cout << "DHCP Packet received with not suitable magic cookie " << dhcp->cookie  <<"  , ignoring and passing it\n";
	 return true;		
	}
 
 return handleOptions(pOffset+DHCP_HEADER_LEN, pLength-DHCP_HEADER_LEN); 
}


bool dhcpsnooper::handleOptions(int pOffset, int pLength)	{
	dhcpoptions = &oldp[pOffset];
	int pos	= 0, len = 0, endtagpos;

	while (dhcpoptions[pos]!=DHCP_OPT_END && (pos < pLength))	{
		if (dhcpoptions[pos]==DHCP_OPT_PAD) pos++;
		if (dhcpoptions[pos]==DHCP_OPT_AGENT)	{
			#ifdef VERBOSE
				cout << "Found OPTION 82 in dhcp packet\n";
			#endif
		 return true;
		}
		len = dhcpoptions[pos+1];					
		pos +=len+2;				 
	}
	endtagpos = pOffset+pos;

	// ---------------------------------------------
	// No Option, so let's spawn one
	
	newiplen = oldiplen+OPTION82LEN;
	//newiplen = oldiplen;
	
	#ifdef VERBOSE
		cout << "Place rest in udp Packet  " << (oldiplen-endtagpos)  <<"\n"; 
	#endif
	
	newp 		= (__u8 *) calloc(newiplen, sizeof(__u8));
	newiphdr	= (struct iphdr *) newp; 
	
	// Reset memory to 0
	bzero(newp, newiplen);
	
	//copy all inclusiv options
	memcpy(newp, oldp, endtagpos);
	
	// leave a gap an copy rest
	memcpy(&newp[endtagpos+OPTION82LEN], &oldp[endtagpos], oldiplen-endtagpos);
	
	// Fill in our new option!!!
	if (!appendOptions82(endtagpos)) return true;
	
	// Now tell system to copy new packet data, not old ones
	changes = true;
	//-----------------------------------------------------------------------	
	// Restly changes, length modification, packet checksums etc.

	// New length for the ip packet
	newiphdr->tot_len =htons(newiplen);
	// New length in the udp packet
	newudphdr	= (struct udphdr *) (newp + (newiphdr->ihl << 2));
	//newudplen	= oldudplen+OPTION82LEN;
	newudplen	= oldudplen;	
	newudphdr->len = htons(newudplen);
	
	// UDP Checksum
	// Might have bugs in it...		
	newudphdr->check = 0;
 	__u8 * tmp =  (__u8*)  calloc(sizeof(struct pseudoudp)+ newudplen+1, sizeof(__u8));	
 	struct pseudoudp *psudp = (struct pseudoudp *) tmp;
	bzero((void*)tmp, sizeof(struct pseudoudp)+ newudplen+1);
	memcpy(tmp+sizeof(struct pseudoudp),newudphdr,newudplen);
	
	psudp->ipdest 	= newiphdr->daddr;
	psudp->ipsource = newiphdr->saddr;
	psudp->zero 	= 0;
	psudp->proto 	= 17;
	psudp->length	= htons(newudplen);
	
	newudphdr->check = in_cksum((u_short *) tmp, newudplen+sizeof(struct pseudoudp));
	free(tmp);
	



	// Recalculating IP checksum
	newiphdr->check = 0;
	newiphdr->check = (unsigned short) in_cksum((unsigned short *)newiphdr, sizeof(struct iphdr));
	

  return true;
}

bool dhcpsnooper::appendOptions82(int pPos)	{

	#ifdef VERBOSE
		printf("Appending option 82 at offset 0x%x\n", pPos);
	#endif
		
	// Evaluation of IFindex and Switch MAC to put in fields....missing
	
	
	memcpy(&newp[pPos], &o82data, OPTION82LEN);	
		
 return true;
}






*/

