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

#include "confparser.h"
#include "tools.h"
#include "networkswitch.h"

extern bool _debug;

/**
 * Loads the specified configuration file from disk
 * and stores it into memory
 * 
 * @param pFile Specifies the config file to be read in
 * @return Returns true on success
 */
bool confparser::loadConfig(char * pFile)	{

	FILE * f;
	int fsize;
	
	reset();
	
	if ((f=fopen(pFile, "r"))==NULL)	{
		cerr << "Could not open config file: " << pFile << "\n";
		exit(1);
	}

	fseek (f, 0, SEEK_END);
	fsize = ftell (f);
	fseek (f, 0, SEEK_SET);
 	
 	config = (char *) calloc(fsize+1, sizeof(char));
 	
	fread(config, sizeof(char), fsize, f);	
	fclose(f);

	workcopy 	= strdup(config);
	last 		= workcopy;

 return true;
}
/**
 * Constructor
 */
confparser::confparser()
{
	RECSTART 		= strdup("recursion start");
	RECSTOP	 		= strdup("recursion stop");  	
	config	 		= NULL;
	workcopy 		= NULL;
	snmpgetpath 	= NULL;
	snmpwalkpath	= NULL;
	listenif		= NULL;
}

/**
 * Destructor
 */
confparser::~confparser()
{
	reset();
	free(RECSTART);
	free(RECSTOP);
	if (snmpgetpath!=NULL) 	free(snmpgetpath);
	if (snmpwalkpath!=NULL) free(snmpwalkpath);	
	if (listenif!=NULL) 	free(listenif);
}

/**
 * Resets the internal parser, infact it resets the internal tokenmemory
 */
void confparser::reset()	{
	token 		= 0;	
	tokenslen 	= 0;
	for (int i=0;i<MAXTOKENS;i++) tokens[i]=NULL;
	
	if (config!=NULL) 	free (config);
	if (workcopy!=NULL)	free (workcopy);
}

/**
 * Finds the position of character in a given string
 * 
 * @param pString Specifies a character String
 * @param pChar Specifies the char to be located in pString
 * 
 * @return returns -1 on failure or the position of the pChar in pString
 * 
 */
int confparser::findpos(char * pString, char pChar)	{
	int i;
	for (i=0;i<strlen(pString);i++)	
		if (pString[i]==pChar) return i;
 return -1;
}

/**
 * Puts the configuration data into a token array.
 * Partially parses the { } characters into special symbols
 * 
 * @return Returns true on success
 */
bool confparser::buildTopologyList()	{
	int	 i = 0 , stop = 0, listidx = 0, lof=0;
	char * tmp = last;


	stop = strlen(tmp);
	while (i<stop)	{
		switch (tmp[i])	{
			case ','	:	{		tmp[i]			= '\0';
									if (strlen(last)>0)	{									
										tokens[listidx] = last; 					
										listidx++;
									}	
									last 			= &tmp[i+1];
									lof=i;
								break;	
							}
							
			case '{'	:	{		if ((lof+1)<i)	{
										tmp[i]			= '\0';	
										tokens[listidx] = last; 
										last 			= &tmp[i];						
										listidx++;
									}
									tokens[listidx] = RECSTART;
									last++;
									listidx++;
									lof=i;
								break;	
							}
							
			case '}'	:	{		
									if ((lof+1)<i)	{
										tmp[i]			= '\0';	
										tokens[listidx] = last; 
										last 			= &tmp[i];						
										listidx++;
									}
									tokens[listidx] = RECSTOP;			
									last++;
									listidx++;
									lof=i;
								break;	
							}
			case '>'	:	{
									tmp[i]			= '\0';	
									tokens[listidx] = last; 
									last 			= &tmp[i+1];						
									listidx++;
									lof=i;
								break;
			}
		}
		i++;		
	}

	tokenslen = listidx;
	
 return true;
}
/**
 * Dumps the internal token memory. Useful to inspect syntax or parse problems
 */

void confparser::dumpTokens()	
{
	int i=0;
	
	cout << "\nI found the following tokens\n";
	while (tokens[i]!=NULL)	cout << "\tToken "<<i<< ": " << tokens[i++] << "\n";
	cout << "\n"; 
}
/**
 * Eats a string from the internal configuration memory.
 * This means it is deleting it.
 * 
 * @param pString Specifies a string which should be eaten from internal configuration string 
 * @return Returns true on success
 */

bool confparser::eatString(char * pString)	{
	int i;
	char tmp[12];
	
	for (i=0;i<strlen(pString);i++)	{
		
		if ((i==0) && (pString[i]=='\n')) continue;
		if (toupper(last[i])!=toupper(pString[i]))	{ 
			memset(&tmp, 0, 12);
			strncpy((char *)&tmp, last, 11);			
			cout << "During Config read: Expected " << pString << " but had " << (char *) & tmp <<".. error in word at position " << i <<"  " << ((int)last[i])<<"\n";
			return false;
		}		
	}
	last+=i;
 return true;
}

/**
 * Gets the string from the internal configuration data up to the line ending
 * 
 * @return Returns config string from actual position to the line ending 
 */

char * confparser::getTilLineEnding()	{
	int i;
	char * tmp = last;

	i=0;
	while((last[i]!='\n') && (i<strlen(last))) i++;
	last[i]='\0';
	last+=i+1;

 return tmp; 
}

/**
 * This function eats the "dhcpserverip" keyword than tries to eat
 * an ip address, the eaten IP address is saved as the dhcp server ip.
 * 
 * @return Return true on success
 */

bool confparser::eatDhcpServerIP()	{
	char * tmp;

	if(!eatString("DHCPSERVERIP") || !eatString("=")) 	return false;
	
	tmp = getTilLineEnding();
	dhcpserverip = new networkip(tmp);
	if(_debug) {
		cout << "Loaded config IP for dhcp server: " << dhcpserverip->toString() << "\n"; 	
	}

 return true;
}

/**
 * This function eats the "dhcprelayip" keyword than tries to eat
 * an ip address, the eaten IP address is saved as the dhcp relay ip.
 * 
 * @return Return true on success
 */

bool confparser::eatDhcpRelayIP()	{
	char * tmp;

	if(!eatString("DHCPRELAYIP") || !eatString("=")) 	return false;
	
	tmp = getTilLineEnding();
	dhcprelayip = new networkip(tmp);
	if(_debug) {
		cout << "Loaded config IP for dhcp relay: " << dhcprelayip->toString() << "\n"; 	
	}

 return true;
}

/**
 * This function eats the "listeninterface" keyword than tries to eat
 * an interfacestring.
 * 
 * @return Return true on success
 */
bool confparser::eatListenIF()	{	
	if(!eatString("listeninterface") || !eatString("=")) 	return false;
	
	listenif = strdup(strtolower(getTilLineEnding()));

	if(_debug) {
		cout << "Loaded listen interface for relayer: " << listenif << "\n"; 	
	}

 return true;
}

/**
 * This function eats the "SNMPGETPATH" keyword than tries to eat
 * a path which will be saved.
 * 
 * @return Return true on success
 */
bool confparser::eatSnmpget()	{
	char * tmp;
	FILE * f;
	if(!eatString("SNMPGETPATH") || !eatString("=")) 	return false;
	
	snmpgetpath = strdup(strtolower(getTilLineEnding()));
	
	if ((f=fopen(snmpgetpath, "r"))==NULL)	{
		cout << "Snmpget with path: " << snmpgetpath << " does not exist, aborting\n";
	 return false;	
	}	else
		fclose(f);
	
	
	if(_debug) {
		cout << "Loaded config snmpgetpath: " << snmpgetpath << "\n"; 	
	}

 return true;
}

/**
 * This function eats the "SNMPWALKPATH" keyword than tries to eat
 * a path which will be saved.
 * 
 * @return Return true on success
 */
bool confparser::eatSnmpwalk()	{
	char * tmp;
	FILE * f;
	if(!eatString("SNMPWALKPATH") || !eatString("=")) 	return false;
	
	snmpwalkpath = strdup(strtolower(getTilLineEnding()));
	
	if ((f=fopen(snmpgetpath, "r"))==NULL)	{
		cout << "Snmpwalk with path: " << snmpgetpath << " does not exist, aborting\n";
	 return false;	
	}	else
		fclose(f);
	
	
	if(_debug) {
		cout << "Loaded config snmpwalkpath: " << snmpgetpath << "\n"; 	
	}

 return true;
}
/**
 * This function eats the "DHCPCONFIGPATH" keyword than tries to eat
 * a path which will be saved. The saved path will be used to store
 * the generated ISC DHCPD configuration data.
 * 
 * @return Return true on success
 */
bool confparser::eatDHCPDConfPath()	{
	char * tmp;
	FILE * f;
	if(!eatString("DHCPCONFIGPATH") || !eatString("=")) 	return false;
	
	dhcpdconfpath = strdup(strtolower(getTilLineEnding()));
	
	
	if(_debug) {
		cout << "Loaded dhcpd config path: " << dhcpdconfpath << "\n"; 	
	}

 return true;
}
/**
 * This functions parses the ipscheme.conf. The data is already in memory
 * but needs to interpreted. This method tries to append the found configurations
 * to the logical tree. E.g. if it finds an IP Address entry with the alias XX,
 * it will look for the switch with alias XX an tries to append a host object
 * to the given Port.
 * 
 * @return Return true on success
 * 
 */
bool confparser::eatIpScheme()	
{
	networkswitch * tmp = NULL; 
	networkip * tmpip 	= new networkip();
	char * alias;
	char * port;
	char * ip; 

	
	if (!stripWhitespaces(last, false)) 	return false;
  	tokens[tokenslen] = strtok (last,",\n");
  	while (tokens[tokenslen] != NULL)	tokens[++tokenslen]= strtok (NULL, " ,\n");
	
	token = 0;
	while (token<tokenslen)	{
		alias = tokens[token++];
		port  = tokens[token++];
		ip	  = tokens[token++];
		
		tmpip->setStringIP(ip);
		
		tmp = (networkswitch *) treeroot->findByAlias(alias);
		if (tmp==NULL)	{
			if(_debug) {
				cout << "Could not find switch with alias ("<< alias <<")\n";
			}
		 continue;
		}

		if (dhcprelayip->is(tmpip))
			tmp->appendPortDhcpd(port, tmpip);
		else
			tmp->appendPortHost(port, tmpip);
						
	
	}
				
	delete tmpip;

 return true;
}

/**
 * Tries to eat the complete base.conf file
 * 
 * @return Return true on success
 */
bool confparser::eatConfig()	
{
	if (!stripWhitespaces(last, false)) 	return false;
	if (!eatDhcpServerIP())					return false;
	if (!eatDhcpRelayIP())					return false;
	if (!eatListenIF())						return false;	
	if (!eatSnmpget())						return false;			
	if (!eatSnmpwalk())						return false;	
	if (!eatDHCPDConfPath())				return false;		
 return true;
}

/**
 * Tries to eat the complete topology.conf
 * 
 * @return Return true on success
 */
bool confparser::eatTopology()	{
	cout << "Please wait, polling switches and building internal representation\n";
	if (!stripWhitespaces(last, true)) 	return false;
	buildTopologyList();
	
	token 		= 0;	
 	treeroot 	= eatSwitch(NULL);

 return treeroot!=NULL;
}

/**
 * This methods eats a complete switch configuration from the configuration data,
 * this is a recusive function as the syntax is recurive to. It interprets the configuration
 * in memory (from topology.conf) and immediatly uses the information to build the logical tree.
 * 
 * @param pParent Specifies the parent of the actual switch which is being spawned
 * @return Return the object of the switch which has just being spawned
 */
networkswitch * confparser::eatSwitch(networkswitch * pParent)
{
        bool resolveMAC = false;
	if (tokens[token++]!=RECSTART) return NULL;
	
	networkip * tmpip 		= new networkip();
	networkswitch * tmp 	= new networkswitch(pParent);
	networkswitch * root;
	
	tmpip->setStringIP(tokens[token++]);
	tmp->setIP(tmpip);
	
	if(_debug) {
		cout << "Spawning switch with IP " <<tmpip->toString() << "\n";
	}


        tmp->setAlias(tokens[token++]);

	
        if (strcmp(strtolower(tokens[token]),"auto")==0)   {        
           resolveMAC = true;
           if (_debug)	{
             cout << "Resolving of MAC Address is left to ARP\n";     
           }
           
        } else	{ 
           tmp->setMAC(tokens[token]);
           resolveMAC = false;
           if(_debug)	{
             cout << "MAC Address specification found in topology, no ARP check\n";
           }
        }
        token++;
        
	tmp->setSNMPConfig(tokens[token++]);


	#ifndef OFFLINETREE
                if (!tmp->loadYourDescription())	{
                        cout <<"Fatal: Could not contact snmp for switch (" << tmp->getIP()->toString() <<", "<<tmp->getAlias()<< ")\n";
                        exit(10);
                }
	
                if (resolveMAC) tmp->resolveYourMac();
                
        	if (!tmp->loadYourPorts())	{
			cout << "Fatal: Could not load ports through snmp of Switch (" << tmp->getIP()->toString() << "), bailing out\n";
			exit(10);
		}	
	#endif
	
	#ifdef OFFLINETREE
		tmp->addPort("port1", 1);
		tmp->addPort("port2", 2);
		tmp->addPort("port3", 1);
		tmp->addPort("port4", 2);		
                tmp->setMAC("01:02:03:04:05:06");
	#endif
	
  

	
	while (tokens[token]!=RECSTOP)	{
		char * onport = tokens[token++];
		
		if (strcmp(strtolower(tokens[token]),"uplink")==0)	{
		        if (pParent==NULL)	{
		          cout << "FATAL: Uplink to no-existant parent\n";
                          exit(1);
		        }
			tmp->appendSwitch(onport, pParent);
			token++;
		}	else
			if (tokens[token]==RECSTART) {
				tmp->appendSwitch(onport, eatSwitch(tmp));
			}	else	{
				root = (networkswitch *) tmp->getRoot();
				tmp->appendSwitch(onport, root, true);
				token++;
			}				
	}
	
	token++;	


	delete tmpip;
 return tmp;
}

/**
 * Generates the ISC DHCP configuration file. Recurses the logical tree.
 * 
 * @return Return true on success 
 */
bool confparser::generateDHCPDOutput()	{
	FILE * f;
	bool tmp;
	
	if ((f=fopen(getDHCPDConfPath(), "w"))==NULL) {
		cout << "Error could not open dhcpd config file: "<<getDHCPDConfPath()<<"\n";
	 return false;
	}
	
	tmp = getROOT()->DHCPDOutput(f);
	
	fclose(f);
	
 return tmp;
}































































