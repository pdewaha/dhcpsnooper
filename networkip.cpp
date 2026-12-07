#include "networkip.h"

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
 */
networkip::networkip()
{
  bin = (unsigned char*) malloc(4);
}

/**
 * Constructor
 * 
 * @param Takes a in_addr structure to initialize the object 
 */
networkip::networkip(struct in_addr * pIP)	{
    char tmp[16];
    bin = (unsigned char*) malloc(4);
    memcpy((void*)bin, (void*) & pIP->s_addr,4);

    sprintf((char*)&tmp,"%u.%u.%u.%u",bin[0],bin[1],bin[2],bin[3]); 
    setStringIP((char *)&tmp);    
}
/**
 * Constructor
 * 
 * @param Takes a String IP Address as Parameter to initialize the object 
 */
					
networkip::networkip(char * pIP)
{
	setStringIP(pIP);
	bin = (unsigned char*)malloc(4);
}
/**
 * Constructor
 * 
 * @param Takes another networkip object, and copies the content of that one 
 */
networkip::networkip(networkip * pIP)
{
	setStringIP(pIP->getStringIP());
}

/**
 * Destructor
 */
networkip::~networkip()
{
	free(stringip);
	free(bin);
}

/**
 * Sets the IP of the object 
 * 
 * @return Returns true on success
 */
bool networkip::setStringIP(char * pIP)	{
	stringip = strdup(pIP);
 return true;
}

/**
 * Returns the IP address as String
 * 
 * @return Returns the IP in string format, e.g.: 192.168.0.1  
 */
char * networkip::getStringIP()	{
 return stringip;
}

/**
 * Compares the current object with a given IP Address
 * 
 * @param String pIP is being compared to the internal ip 
 * @return Returns whether pIP equals the stored IP, true on success
 */

bool networkip::is(char * pIP)	{
	int result = strcmp(pIP,getStringIP());
	//cout << "Comparing " << pIP <<  ".."  << getStringIP( )<< "..." << result <<"\n";	
 return (result==0);
}
/**
 * Compares the current object with a given networkip address object
 *
 * @param Oject pIP is being compared to the internal ip 
 * @return Returns whether pIP equals the stored IP, true on success 
 */
bool networkip::is(networkip * pIP)	{
	
 return is(pIP->getStringIP());
}

/**
 * Returns the IP address as String
 * 
 * @return Returns a String of the internal ip 
 */
char * networkip::toString()	{
 return getStringIP();
}

/**
 * Returns IP address in Byte format (4bytes long)
 * 
 * @return Returns the internal IP in binary format, 4Bytes, big endian style
 */
unsigned char * networkip::toBin()	{
        char * tmp      = strdup(toString());
        char * p        = tmp;
        char * tok      = NULL;  
        int co1 	= 0;
        int i           = 0;  
                                        
        tok = strtok(tmp, ".");
        while(tok!=NULL)        {
          sscanf(tok, "%u", &co1);
          bin[i++]=(unsigned char) co1;
          tok=strtok(NULL,".");
  }
                                                                                                        
  free(p);
 return bin;
}
