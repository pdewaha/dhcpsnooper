#include "MAC.h"
#include "networkcomponent.h"
#include "port.h"
#include "networkswitch.h"
#include "host.h"
#include "snmpc.h"
#include "tools.h"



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
 * @param pParent Specifies the parent networkcomponent of the this switch
 */

networkswitch::networkswitch(networkcomponent * pParent)	: networkcomponent(pParent)
{
	numports	= 0;
	ObjectType 	= NC_SWITCH;
	alias		= NULL;
	snmpconfig	= NULL;
	descr		= NULL;
}

/**
 * Destructor 
 */

networkswitch::~networkswitch()	{
	if (alias!=NULL) 	free(alias);
	if (snmpconfig!=NULL) 	free(snmpconfig);
	if (descr!=NULL)	free(descr);
}

/**
 * Returns the ID of a port for the given Networkcomponent which is connected on it
 * 
 * @param pConnection The network component we are trying to seek on this port
 * @return Returns the label of the Port which has a connection to the specified network component 
 */

char * networkswitch::getPortForConnection(networkcomponent * pConnection)	{

	for (int i=0;i<numports;i++)
		if (ports[i]->hasConnection(pConnection))
			return ports[i]->getID();

 return "N/A";
}

/**
 * Returns the Interface index of the port which is connected to the given networkcomponent
 * 
 * @param pConnection The network component we are trying to seek on this port
 * @return Returns the interfaceindex of the Port which has a connection to the specified network component  
 */

int networkswitch::getIFIdxForConnection(networkcomponent * pConnection)	{

	for (int i=0;i<numports;i++)
		if (ports[i]->hasConnection(pConnection))
			return ports[i]->getIFIDX();

 return -1;
}

/**
 * Sets the alias of the switch 
 * 
 * @param pString Contains the alias name of the switch
 */

void networkswitch::setAlias(char * pString)	{
	alias = strdup(pString);	
	if (_debug) {
		cout << "Setting alias for switch to (" << pString <<")\n";
	}	
}

/**
 * Sets the snmp configuration needed for authentification during snmp query
 * 
 * @param pString Contains the authentification string for the NET:SNMP tools 
 */

void networkswitch::setSNMPConfig(char * pString)	{
	snmpconfig = strdup(pString);	
	if (_debug) {
		cout << "Setting snmpconfig for switch to (" << pString <<")\n";
	}
}

/**
 * Check if the string parameter is equal to the current switch alias
 * @param pString an alias string
 * @return Returns true if the alias of the switch equals the parameter  
 */

bool networkswitch::isAlias(char * pString)	{
	if(_debug) {
		//cout << "Alias comparision " << getAlias() << " and " << pString << "\n";
	}	 
 return (alias!=NULL) && (strcmp(pString, alias)==0);	
}

/**
 * Returns the index (of the port array) of the port which has the given parameter as ID
 * 
 * @param pID The ID of the port we are trying to seek
 * @return returns the index in the ports array for the port with specified ID 
 */

int networkswitch::getPortIdx(char * pID)	{
	for (int i=0;i<numports;i++)
		if (ports[i]->is(pID)) return i;
 return -1;		
}

/**
 * Returns the index (of the port array) of the port which has the given parameter as Interfaceindex
 * 
 * @param pIFIDX The Interfaceindex of the port we are trying to seek
 * @return Returns the index in the ports array for the port with specified Interfaceindex
 */
int networkswitch::getPortIdx(int pIFIDX)	{
	for (int i=0;i<numports;i++)
		if (ports[i]->is(pIFIDX)) return i;
 return -1;		
}

/**
 * Adds a port with the specified ID and Interfaceindex to the switch
 * 
 * @param pID The ID as string of the port, e.g.: fe0/1
 * @param pIFIDX The interface index of the port, e.g.: 10
 *  
 * @return Returns true on success  
 */

bool networkswitch::addPort(char * pID, int pIFIDX)	{
	ports[numports++] = new port(this, pID, pIFIDX);
	if(_debug) {
		cout << "Appending Port (" << pID << "," << pIFIDX << ") on Switch (" << getIP()->toString()<<", "<< getAlias() << ")\n";
	}
 return true;	
}

/**
 * Appends an uplink to the acutal switch. The Uplink will be added to the port which has the parameter as ID
 * 
 * @param pID  The ID of the port where the uplink should be appended to
 * @return Returns true on success  
 */

bool networkswitch::appendUplink(char * pID)	
{
	int i;
	if(_debug) {
		cout << "Appending UPLINK for switch (" << getIP()->toString() <<") in Port (" << pID << ") \n";
	}

	if ((i=getPortIdx(pID))==-1)	{
		cout << "On Switch (" <<getIP()->toString()<<", "<< getAlias() << ", " ") should append Uplink for Port ("<< pID <<") , but port does not exists on this switch\n"; 
	 return false;
	}
		
	ports[i]->appendConnection(getParent());

 return true;
}


/**
 * Appends a Host to the port with the given ID
 * 
 * @param pID ID of the port where the host should be appended to
 * @param pIP The IP of the host which should be appended
 * @return Returns true on success 
 */

bool networkswitch::appendPortHost(char * pID, networkip * pIP)	{
	int i;
	host * tmp = new host(this);
	tmp->setIP(pIP);

	if (_debug) {
		cout << "Appending Host for switch (" << getIP()->toString() <<") in Port (" << pID << ")\n";
	}

	if ((i=getPortIdx(pID))==-1)	{
		cout << "On Switch (" <<getIP()->toString()<<", "<< getAlias() << ", " << getMAC()->toString() << ") should append Host for Port ("<< pID <<") , but port does not exists on this switch\n"; 
	 return false;
	}
	
	if (ports[i]->hasConnections() && ports[i]->getFirstConnection()->isType(NC_SWITCH))	{
		if (_debug)	{
			cout << "Failed appending host to port " << pID << " of switch ("<<getIP()->toString()<<"), it already has a switch on that ports!!\n";
		}
		return false;		
	}

	ports[i]->appendConnection(tmp);
	

 return true;	
}

/**
 * Appends the DHCPD to the port with the given ID
 *  
 * @param pID ID of the port where the dhcpd should be appended to
 * @param pIP The IP of the dhcpd which should be appended
 * @return Returns true on success 
 */
bool networkswitch::appendPortDhcpd(char * pID, networkip * pIP)	{
	int i;
	
	dhcpd * tmp = new dhcpd(this);
	tmp->setIP(pIP);
	
	if (_debug) {
		cout << "Appending Dhcpd for switch (" << getIP()->toString() <<") in Port (" << pID << ")\n";
	}

	if ((i=getPortIdx(pID))==-1)	{
		cout << "On Switch (" <<getIP()->toString()<<", "<< getAlias()  << ", " << getMAC()->toString() << ") should append Dhcpserver for Port ("<< pID <<") , but port does not exists on this switch\n"; 
	 return false;
	}
	
	if (ports[i]->hasConnections() && ports[i]->getFirstConnection()->isType(NC_SWITCH))	{
		if (_debug)	{
			cout << "Failed appending dhcpd to port " << pID << " of switch ("<<getIP()->toString()<<"), it already has a switch on that ports!!\n";
		}
		return false;		
	}

	ports[i]->appendConnection(tmp);
	
 return true;	
}
	
/**
 * Appends a switch to the port with the given ID
 * 
 * @param pID ID of the port where the switch should be appended to
 * @param pSwitch The Switch which should be appended
 * @param pRedundant Specifies this link is a redundant link
 * @return Returns true on success 
 
 */	
bool networkswitch::appendSwitch(char * pID, networkswitch * pSwitch, bool pRedundant)	{
	int i;	
	if (_debug) {	
		cout << "Appending Switch("<< pSwitch->getIP()->toString()<<") to port " << pID << " of switch ("<<getIP()->toString()<<")\n";
	}

	if ((i=getPortIdx(pID))==-1)	{
		cout << "On Switch (" <<getIP()->toString()<<", "<< getAlias()  << ", " << getMAC()->toString() << ") should append Switch for Port ("<< pID <<") , but port does not exists on this switch\n"; 
	 return false;	
	}
	
	if (ports[i]->hasConnections())	{
		if (_debug)	{
			cout << "Failed appending Switch("<< pSwitch->getIP()->toString()<<") to port " << pID << " of switch ("<<getIP()->toString()<<"), it already has configured ports!!\n";
		}
		return false;		
	}
	
	ports[i]->appendConnection(pSwitch);
	if(pRedundant) ports[i]->setRedundant(true);
 return true; 
}


/**
 * Dumps information about the actual object and its ports 
 * @param pDeadstoo specfies if ports without connections to networkcomponents should be printed too
 */
void networkswitch::dump(bool pDeadsToo)	{
	int i, j, depth = getDepth();
	networkswitch * tmp ;
	
	if (!isRoot())	{
		for (i=0;i<(depth*2);i++) cout <<"       ";
		cout<<"|\n";
		for (i=0;i<(depth*2);i++) cout <<"       ";	
		cout<<"|---";
	}
	networkswitch * par = (networkswitch *) getParent();
	cout  << (isRoot() ? "" : par->getPortForConnection(this)) << " SWITCH("<<getIP()->toString()<<", "<< getAlias() << ", "<< ((getMAC()!=NULL) ? getMAC()->toString() : "no MAC lookup")  << ", snmpconfig: " << getSNMPConfig() << ") "<< (isRoot() ? " <<<< TOP" : "") <<"\n";
	
	for (i=0;i<numports;i++)	ports[i]->dump(pDeadsToo);
}

/**
 * Used to iterate through the tree to find a networkcomponent with the specified IP address
 * 
 * @param The IP we are trying to seek in the tree structure
 * @return returns the networkcomponent with the specified IP or NULL 
 */
networkcomponent * networkswitch::findByIP(networkip * pIP)	{
	int i;
	networkcomponent * tmp;
	networkswitch * tmp2;

	for (i=0;i<numports;i++)	{
		if(!ports[i]->hasConnections()) continue;
		tmp2 = (networkswitch *) ports[i]->getFirstConnection();	
		if (!ports[i]->isUplink() && tmp2->isType(NC_SWITCH))	{			
			tmp = tmp2->findByIP(pIP);
			if (tmp!=NULL) return tmp;
		}	else
			tmp =  ports[i]->findByIP(pIP);
			if (tmp!=NULL) return tmp;
	}	

 return NULL;
}

/**
 * Used to iterate through the tree to find a switch with the specified alias
 * 
 * @param The alias we are trying to seek in the tree structure
 * @return returns the switch with the specified alias or NULL  
 */

networkcomponent * networkswitch::findByAlias(char * pAlias)	{
	int i;
	networkcomponent * tmp;
	networkswitch * tmp2;
	
	if(isAlias(pAlias)) return this;

	for (i=0;i<numports;i++)	{
		if(!ports[i]->hasConnections()) continue;
		tmp2 = (networkswitch *) ports[i]->getFirstConnection();

		if (!ports[i]->isUplink() && tmp2->isType(NC_SWITCH))	{			 
			tmp = tmp2->findByAlias(pAlias);
			if (tmp!=NULL) return tmp;
		}
	}	

 return NULL;
}
/**
 * Tries to read a portlist via SNMP from the switch and builds an internal representation of those
 * 
 * @return returns true on success  
 */

bool networkswitch::loadYourPorts()	{
	char * tmp = snmpc::getIFIndexesFromSwitch(this);
	char * p;
	char * label;
	int i;
	
	if (tmp==NULL) return false;

	p = strtok(tmp, "\n");
	
	while (p!=NULL) {
		i = atoi(stripWhitespaces(p,true));	
		label = stripWhitespaces(snmpc::getIFlabel(this, i),true);
		if (label==NULL) {
			free(tmp);
		 return false;
		}	else	{
			addPort(label, i);
			free(label);

			p = strtok(NULL, "\n");
		}	
	}
	
	free(tmp);

 return true;
}

/**
 * Tries to find out MAC address of the switch by using ARP
 * 
 * @return returns true on success  
 */


bool networkswitch::resolveYourMac()	{
	
	MAC * tmp = snmpc::getMACFromSwitch(this);
	
	setMAC(tmp->toString());
	delete tmp;

	if (_debug) {
		cout << "Switch ("<< getAlias() <<"," << getIP()->toString() << "), i looked up my MAC Address (" <<  mymac->toString() << ")\n";
	}

 return true;	
}

/**
 * Function is recursively being executed to generate the ISC DHCPd configfile
 * 
 * @param f specifies an open FILE struct where the configoutput should be appended
 * @return returns true on success   
 */
bool networkswitch::DHCPDOutput(FILE * f)	{
	int i;

	if(_debug) {
	  cout << "Generating output for hosts on switch (" << getAlias()  <<")\n";
	}


	for (i=0;i<numports;i++)	{
		if(!ports[i]->hasConnections()) continue;
		ports[i]->DHCPDOutput(f);
	}
}


/**
 * Prints out a list of all available ports on this switch
 */
void networkswitch::dumpYourPorts()	{
	cout << "Interfaces for switch with IP ("<< getIP()->toString() <<")\n\n";
	cout << "IFIndex\t\tIFLabel\n";
	for (int i=0;i<numports;i++)	
		cout << "\t" << ports[i]->getIFIDX() <<"\t\t" << ports[i]->getID() <<"\n";
}

/**
 * Contacts the switch via snmp to evaluate some description information
 * 
 * @return returns true on success 
 */

bool networkswitch::loadYourDescription()	{
  char * tmp;
  
  tmp = snmpc::loadDescription(this);
  if(tmp==NULL) return false;

  descr = strdup(tmp);
  
  free(tmp);
 return true;
}


/**
 * Prints out the evaluated description of the switch 
 */

void networkswitch::dumpYourDescription()	{
  if (descr!=NULL)	cout << "SNMP Description: " << descr << "\n";
}


/**
 * Returns the port for the given port ID, ID means here a text string which is found out by snmp. E.g. "FE0/1"
 * 
 * @param pID The ID of the port we are trying to seek, e.g: fe0/1
 * @return returns the port object with the specfied ID or NULL if not found 
 */

port * networkswitch::getPort(char * pID)	{
	int i = getPortIdx(pID);
	if  (i==-1) return NULL;	
 return ports[i];
}


/**
 * Returns the port for the given port Interfaceindex, the interfaceindex is 
 * found out through snmp, which means the interfaceindex is fact delivered from the switch itself
 * 
 * @param pIFIDX The interface index of the port we are trying to seek
 * @return  returns the port object with the specified interface index of NULL if not found
 */
port * networkswitch::getPort(int pIFIDX)	{
	int i = getPortIdx(pIFIDX);
	if  (i==-1) return NULL;	
 return ports[i];
}
	



















