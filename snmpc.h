#ifndef SNMPC_H_
#define SNMPC_H_

#include "networkswitch.h"
#include "MAC.h"

/**
 * This is mainly a static class which delivers functions to
 * query snmp hosts. In this cases it queries the switches.
 * It contacts them and evaluates the output. It uses
 * the NET:SNMP tools to contact the SNMP agents. 
 */
class snmpc
{
public:
	snmpc();
	virtual ~snmpc();
	
	static bool printSWITCHInfos(char * pIP);
	
	static int getBridgePort(networkswitch * pSwitch, MAC * pMAC);
	static int getIFindex(networkswitch * pSwitch, int pBridgePort);
	static char * getIFlabel(networkswitch * pSwitch, int pIFindex);
	static int getPortIFIDX(networkswitch * pSwitch, MAC * pMAC);
	static char * getPortLabel(networkswitch * pSwitch, MAC * pMAC);	
	static MAC * getMACFromSwitch(networkswitch * pSwitch);
	static char * execute(char * pCommand, networkswitch * pSwitch, char * pOID);
	static char * getIFIndexesFromSwitch(networkswitch * pSwitch);
	static char * loadDescription(networkswitch * pSwitch);
};

#endif /*SNMPC_H_*/
