#ifndef NETWORKSWITCH_H_
#define NETWORKSWITCH_H_

#define MAXPORTS 400

#include "MAC.h"
#include "networkip.h"
#include "networkcomponent.h"
#include "port.h"
#include "host.h"
#include "dhcpd.h"

/**
 * Networkswitch represents a switch in a network environement.
 * It is used represent a switch in the logical tree structure.
 * It delivers some basic functionality like storing IP Address,
 * authentification for SNMP queries. Some functions to manage
 * the ports of the Switch etc.
 * 
 */
class networkswitch : public networkcomponent
{
	
private:

/// Array of ports storing the port objects
	port * ports[MAXPORTS];
	
/// Amount of mounted ports
	int numports;
	
/// String storing Alias of this switch
	char * alias;
	
/// String containing the authentification for NET:SNMP commands
	char * snmpconfig;
	
/// Contains a description received through SNMP 
	char * descr;
	
public:
	networkswitch(networkcomponent * pParent);
	virtual ~networkswitch();

	bool loadYourDescription();
	bool loadYourPorts();
	bool resolveYourMac();	
	void dumpYourPorts();
	void dumpYourDescription();
	
	bool appendUplink	(char * pID 							);
	bool appendPortIP	(char * pID, 	networkip * pIP			);	
	bool appendPortHost	(char * pID, 	networkip * pIP			);
	bool appendPortDhcpd(char * pID,	networkip * pIP			);
	bool appendSwitch	(char * pID,	networkswitch * pSwitch,bool pRedundant = false	);
	networkcomponent * findByIP(networkip * pIP);	
	networkcomponent * findByAlias(char *pAlias);
	
	void setAlias(char * pString);
	void setSNMPConfig(char * pString);
	bool isAlias(char * pString);
	void dump(bool pDeadsToo =false);
	char * getPortForConnection(networkcomponent * pConnection);
	int getIFIdxForConnection(networkcomponent * pConnection);

	int getNumPorts()						{ return numports;	}	
	char * getAlias()						{ return alias; }
	char * getSNMPConfig()					{ return snmpconfig; }

	port * getPort(char * pID);
	port * getPort(int pIFIDX);

	int getPortIdx(int pIFIDX);
	int getPortIdx(char * pID);
	bool addPort(char *pID, int pIFIDX);
	bool DHCPDOutput(FILE * f);
};

#endif /*NETWORKSWITCH_H_*/

