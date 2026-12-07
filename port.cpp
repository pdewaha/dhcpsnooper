#include "port.h"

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
#include <ctype.h>
#include <iostream>
using namespace std;

#include "networkswitch.h"

extern bool _debug;


/**
 * Constructor
 * 
 * @param pOwner the owner of this port (a switch object)
 * @param pID The Id of the this port, e.g.: fe0/1
 * @param pPortConnection The object which is behind this connection, host, switch or dhcpd
 */
port::port(networkcomponent * pOwner,char * pID, int pIFIDX , networkcomponent * pPortConnection)
{
	ID 				= strdup(pID);
	ifidx			= pIFIDX;	
	redundant		= false;
	conns			= new linkedlist();
	owner			= pOwner;	
	if (pPortConnection != NULL) conns->append(pPortConnection);
}

/**
 * Destructor 
 */
port::~port()
{
	delete conns;
	free(ID);
}

/**
 * Appends a connection to this port, a connection means here a networkcomponent like a switch, host etc..
 * 
 * @param pConnection The networkcomponent append to this port
 * @return returns true on success 
 */
bool port::appendConnection (networkcomponent * pConnection)	{
	conns->append(pConnection);
 return true;
}
/**
 * Recursive dump method called during a topology printout. 
 * This method invokes the dump method of all its connections.
 * 
 * @param pDeadstoo specifies if ports without connection are printed to during dump printouts 
 */

void port::dump(bool pDeadstoo)	{
	int i, j, depth = owner->getDepth();
	
	if (!pDeadstoo && !hasConnections()) return;
	
	for (j=0;j<((depth*2)+1);j++) cout <<"       ";
	cout<<"|--- PORT ("<< getID() << ", "<< getIFIDX() <<")";


	if (isUplink())	{	
			cout<< " >> IS UPLINK\n";
	 return;		
	}

	if (isRedundant())	{		
		cout << " >> IS REDUNDANT connection to SWITCH (" << ((networkswitch *) getFirstConnection())->getAlias() <<").. not recursing\n";
	 return;
	}	

	cout << "\n";

	for (i=0;i<conns->count();i++)	conns->getNum(i)->dump(pDeadstoo);
	
	cout << "\n";
		
 return;
}


/**
 * findByIp is recursiveley called during a tree traversal
 * to find an IP address. This method checks all its connections
 * to find the connection with the specified ip adddress.
 * 
 * @param pIP the IP of the networkcomponent we are trying to seek
 * @return returns the networkcomponent for specified IP or NULL 
 */

networkcomponent * port::findByIP(networkip * pIP)	{
	int i;
	networkcomponent * tmp;
	
	for (i=0;i<conns->count();i++)	{
		tmp = conns->getNum(i);
		if (tmp->isType(NC_HOST) || tmp->isType(NC_DHCPD) )
				if (tmp->getIP()->is(pIP)) 	return tmp;

	}
 return NULL;	
}

/**
 * Checks whether this port is an uplink to the father switch
 * 
 * @return returns true if this port contains or is an uplink to the father switch 
 */

bool port::isUplink()	{
	networkcomponent * tmp;
	if (conns->count()!=1) return false;
	tmp = conns->getNum(0);
	
	if ((void*)tmp==(void*)owner->getParent()) return true;

 return false;
}

/**
 * Recurisvely called method which is called during the tree traversal.
 * At this level the ISC DHCP config file is being generated for the connections
 * on this port. Every port on every switch add it's part of the config file
 * to the specified file descriptor.
 * 
 * @param f specifies an open FILE handle where the configuration for the ISC DHCPD is being appended to
 * @return returns true on success 
 */


bool port::DHCPDOutput(FILE * f)	{
	char tmp[2000];
	char ip[10];
	char onerange[50];	
	networkswitch 		* swi;
	networkcomponent 	* tmpcomp;	
	int i;
	char * ranges;
	char * comment	=	"#---------------------------------------------------------------------------------\n" 	
						"#\n"
						"# Switch: %s\n"
						"# Port: %s\n"
						"# Assigned IP addresses: %s\n"
						"#\n\n";

	char * tmpform 	= 	"class \"%s-%s-%u\"\n"
					  	"{\n"
					  	" match if (\n\n"	
					  	"                 # Matches the edge-switch\n"
					  	"                 binary-to-ascii (16,  8, \":\",  substring ( option agent.remote-id,  2, 6)  ) = \"%s\"\n"
					  	"            and\n\n"
					  	"                 # Matches the Port connection (Interface index) of the edge-switch\n"
					  	"                 binary-to-ascii (10, 32, \"\",   suffix    ( option agent.circuit-id, 4)     ) = \"%u\"\n"
					  	"           );\n"
					  	"}\n"
					  	"\n"
					  	"pool {\n"
					  	"%s\n"
					  	"  allow members of \"%s-%s-%u\";\n"
					  	"}\n\n\n";	
	
	if (!isUplink() &&	!isRedundant()	&&	getFirstConnection()->isType(NC_SWITCH))	{				
		swi = (networkswitch*) getFirstConnection();
		if (swi->DHCPDOutput(f)==false) return false;		
	 return true;				
	}
	
	
	
	ranges = (char*)malloc(strlen("  range 123.123.123.123;\n")*conns->count());
	ranges[0] = '\0';

	for (i=0;i<conns->count();i++)	{
		tmpcomp = conns->getNum(i);		
		if (!tmpcomp->isType(NC_HOST)) continue;	
		sprintf((char*)&onerange, "%s  ", tmpcomp->getIP()->toString()); 
		strcat(ranges, (char*)&onerange);
	}


	sprintf((char*) &tmp, comment,	((networkswitch *)owner )->getAlias(),
									getID(),
									ranges
			);
			
	ranges[0] = '\0';

	for (i=0;i<conns->count();i++)	{
		tmpcomp = conns->getNum(i);		
		if (!tmpcomp->isType(NC_HOST)) continue;	
		sprintf((char*)&onerange, "  range %s;\n", tmpcomp->getIP()->toString()); 
		strcat(ranges, (char*)&onerange);
	}

	
	fputs((char*) &tmp, f);

	sprintf((char*) &tmp, tmpform, 
	
								// Name for Class
								((networkswitch *)owner )->getAlias(),	
								getID(),
								getIFIDX(),
								// -------
								
								
								// Data for the matching, MAC and IFidx												
								((networkswitch *)owner )->getMAC()->toString(),	
								getIFIDX(),								
								//--------	

								// The precooked ranges
								ranges,
								// -------
																																																
								// Name for member
								((networkswitch *)owner )->getAlias(),
								getID(),
								getIFIDX()
								// -------
								);
	
	fputs((char*) &tmp, f);

	free(ranges);
		
 return true;
}

