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
using namespace std;

extern bool _debug;

/**
 * Constructor
 * 
 * @param Takes a character string as MAC e.g.: 0A:0A:0A:0A:0A:0A
 */
MAC::MAC(char * pMAC)
{
	mac = (char *) malloc(18);
	oid = (char *) malloc(24);
	bin = (unsigned char *) malloc(7);	
	
	setStringMAC(pMAC);
}

/**
 * Destructor 
 */

MAC::~MAC()
{
	free(mac);
	free(bin);
	free(oid);
}

/**
 * Sets the MAC address to the new given one
 * 
 * @param Mac address in String notation, e.g.: 0A:0A:0A:0A:0A:0A
 */
bool MAC::setStringMAC(char * pMAC)	{
	mac = strcpy(mac, pMAC);

	convertToBin();
	convertToOID();
	sprintf(mac, "%x:%x:%x:%x:%x:%x", (int)bin[0],(int)bin[1],(int)bin[2],(int)bin[3],(int)bin[4],(int)bin[5] );
	
	if(_debug)	{
		cout << "MAC, got String: "<<pMAC<<" converted it into bin and OID " << oid << "\n";
	}
 return true;	
}
/**
 * Converts the internal MAC String to binary format using 6 bytes
 * 
 * @return Returns true on success
 */
bool MAC::convertToBin()	{
	char * tmp 	= strdup(toString());
	char * p 	= tmp;
	char * tok	= NULL;
	int	co1		= 0;
	int i		= 0;
	
	tok = strtok(tmp, ":");
	while(tok!=NULL)	{
		sscanf(tok, "%hx", &co1);
		bin[i++]=(char) co1;
		tok=strtok(NULL,":");
	}

	free(p);
 return true;		
}

/**
 * Converts the internal MAC String to OID format, e.g.: 0A:0A:0A:0A:0A:0A to 10.10.10.10.10.10
 * 
 * @return Returns true on success
 */
bool MAC::convertToOID()	{
	sprintf(oid, ".%u.%u.%u.%u.%u.%u", bin[0],bin[1], bin[2],bin[3],bin[4],bin[5] );
 return true;	
}
