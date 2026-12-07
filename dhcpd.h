#ifndef DHCPD_H_
#define DHCPD_H_

#include "host.h"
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
using namespace std;


/**
 *	dhcpd represents the software itself in the
 *	tree structure, it is derived from host
 * 	as it has similiar aspects
 */
class dhcpd : public host
{
public:
	dhcpd::dhcpd(networkcomponent * pParent);
	virtual ~dhcpd();
	
	void dump(bool  pDeadsToo = false);
};


#endif /*DHCPD_H_*/
