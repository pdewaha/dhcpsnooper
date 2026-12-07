#ifndef RELAY_H_
#define RELAY_H_

#include <sys/socket.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <limits.h>
#include <net/if.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include <pwd.h>
#include <grp.h>
#include <netdb.h>
#include <linux/types.h>
#include <linux/capability.h>
#include <sys/prctl.h>
#include <net/if_arp.h>

#include "snoop82.h"
#include "dhcpstruct.h"



struct namelist {
	char name[IF_NAMESIZE];
	struct in_addr addr;
	struct namelist *next;
};

struct interface {
	int index;
	struct in_addr addr;
	struct interface *next;
};

/**
 * The Relay class is a regular dhcp relayer.
 * It listens for clients packets and forwards them to
 * the server and vice versa. It is running in an 
 * endless loop. The configuration is read from confparser
 */
class relay	{
private:


	int fd;
	int opt;
	struct ifreq ifr;
	struct sockaddr_in saddr;
	size_t buf_size;
	struct dhcp_packet *packet;
	

	struct namelist 	* interfaces;
	struct namelist 	* except;
	struct interface	* ifaces;
	struct namelist 	* servers;
	struct in_addr		  gwaddr;
	int debug;
	  
  
	// --------------------
  	int iface_index;
	struct in_addr iface_addr;
	struct interface *iface;
	
	ssize_t sz;
	struct msghdr msg;
	struct iovec iov;
	struct cmsghdr *cmptr;
	struct in_pktinfo *pkt;
	
	union {
	    struct cmsghdr align;
    	char control[CMSG_SPACE(sizeof(struct in_pktinfo))];
	} control_u;
		
		
	snoop82 * snooper;
			
public:
	bool addServer(char * pServer); // DHCP Server or IP Address
	bool addForwardIF(char * pIF);	// DCHP Requests are forwarded using broadcast to this interface
	bool addListenIF(char * pIF);	// DHCP Requests are being taken from here
	bool addDeafIF(char * pIF);		// Don't treat Requests coming from this interface
	struct namelist * handleIF(char *pIF);		// Common to all interface handlings
	bool init();
	bool work();
	bool handleBootRequest();
	bool handleBootReply();
	relay();
	virtual ~relay();
};

#endif /*RELAY_H_*/
