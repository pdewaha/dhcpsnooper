#include "snmpc.h"
#include "nettree.h"
#include "tools.h"

extern nettree 	* tree;

extern bool _debug;

/**
 * Constructor
 */

snmpc::snmpc()
{
}


/**
 * Destructor
 */
snmpc::~snmpc()
{
}


/**
 * Executes a command and evaluates the return code and the resulting output
 * 
 * @param pCommand specifies the command which should be executed
 * @param pSwitch specfies on which the query is being executed
 * @param pOID the OID which should be looked up  
 * @return returns the output of the NET:SNMP tools, the lookuped SNMP data
 */

char * snmpc::execute(char * pCommand, networkswitch * pSwitch, char * pOID)	{
	char tmp[400];
	char * result;
	int exitcode, fsize;
	FILE * f;
	
	
	if(_debug) {
		//cout << "SNMP: Querying switch  (" << pSwitch->getIP()->toString() << ") for OID (" << pOID <<")\n";
	}


	sprintf((char *) &tmp, "%s %s %s %s %s %s", 
							pCommand, 
							pSwitch->getSNMPConfig(), 
							"-Ovq", 
							pSwitch->getIP()->toString(), 
							pOID,
							"> /tmp/dhcpdproxy.result 2>/tmp/dhcpdproxy.errors"	);
	
	exitcode = system((char *) tmp);

	if (exitcode!=0)	{
		if(_debug) {
			cout << "Error during execution of snmp command: "<< (char*)&tmp  <<"\n";
		}

	 return NULL;
	}
	
	if ((f=fopen("/tmp/dhcpdproxy.result","r"))==NULL)	{
		cout << "Error during evaluation of snmp data, file not found problem\n";
	 return NULL;
	}
	
	fseek (f, 0, SEEK_END);
	fsize = ftell (f);
	fseek (f, 0, SEEK_SET);
 	
 	result = (char *) calloc(fsize+1, sizeof(char)); 	
	fread(result, sizeof(char), fsize, f);	
	fclose(f);
	
	if(strlen(result)==0)	{
		if(_debug) {
			cout << "Snmp Command returned nothing: "<< (char*)&tmp  <<"\n";
		}

		free(result);
	 return NULL;
	}

	if(_debug) {
//		cout << "SNMP GET execution returned exitcode " << exitcode<<" with result " << result << " and commandline: "<< (char *)&tmp << "\n";
	}	

 return result;
}


/**
 * Finds out the bridge port which was used to bridge a packet with the specified mac address
 * 
 * @param pSwitch the switch which should be asked
 * @param MAC the mac address which should be looked up
 * @return returns the bridge number as int
 */

int snmpc::getBridgePort(networkswitch * pSwitch, MAC * pMAC)	{
	char tmp[100];
	char * result;
	int bp;

	sprintf((char*)&tmp, "%s%s", ".1.3.6.1.2.1.17.4.3.1.2", pMAC->toOid());
	
	result = execute(tree->getConfig()->snmpget(), pSwitch, (char *) &tmp);
	if (result==NULL) {
		cout << "Could not fetch BridgePort Information from Switch ("<< pSwitch->getIP()->toString()<<")\n";
	 return -1;
	}
	
	bp = atoi(result);
	free(result);
	
 return bp; 
}

/**
 * Finds out the Inderface index which was used to pass a packet with the specified mac address
 * 
 * @param pSwitch the switch which should be asked
 * @param pBridgePort specifies the bridge port which should be looked up
 * @return returns the interfaceindex as int
 */

int snmpc::getIFindex(networkswitch * pSwitch, int pBridgePort)	{
	char tmp[100];
	char * result;
	int ifidx;
	
	sprintf((char*)&tmp, "%s.%d", ".1.3.6.1.2.1.17.1.4.1.2", pBridgePort);
	
	result = execute(tree->getConfig()->snmpget(), pSwitch, (char *) &tmp);
	if (result==NULL) {
		cout << "Could not fetch Interface Index Information from Switch ("<< pSwitch->getIP()->toString()<<")\n";
	 return -1;
	}
	
	ifidx = atoi(result);
	free(result);
	
 return ifidx; 
}

/**
 * Get label of the switch for a givene interface index
 * 
 * @param pSwitch the switch which should be asked
 * @param pIFIndex the interfaceindex which should be transformed into a name
 * @return returns a string, the name of the port
 */

char * snmpc::getIFlabel(networkswitch * pSwitch, int pIFindex)	{
	char tmp[100];
	char * result;

	sprintf((char*)&tmp, "%s.%d", ".1.3.6.1.2.1.31.1.1.1.1", pIFindex);	
	
	result = execute(tree->getConfig()->snmpget(), pSwitch, (char *) &tmp);
	if (result==NULL) {
		cout << "Could not fetch Interface Label Information from Switch ("<< pSwitch->getIP()->toString()<<")\n";
	 return NULL;
	}

 return result;
}

/**
 * Tries to find out the MAC address for a given Switch, by using the ARP table
 * 
 * @param pSwitch the switch which should be looked up
 * @return returns the a MAC object containing the mac of the switch or NULL
 */

MAC * snmpc::getMACFromSwitch(networkswitch * pSwitch)	{
	char * result;
	int exitcode, fsize,i,hits;
	MAC * smac;
	FILE * f;
	char command[500];

	sprintf((char*)&command, "%s %s %s", "arp", pSwitch->getIP()->toString(), "| tail -n 1 | awk '{print $3}' > /tmp/arp.result"); 

	exitcode = system((char *) command);

	if (exitcode!=0)	{
		if(_debug) {
			cout << "Error during execution of MAC arp command: "<< (char*)&command  <<"\n";
		}
	 return NULL;
	}
	
	if ((f=fopen("/tmp/arp.result","r"))==NULL)	 return NULL;
		
	fseek (f, 0, SEEK_END);
	fsize = ftell (f);
	fseek (f, 0, SEEK_SET);
 	
 	result = (char *) calloc(fsize+1, sizeof(char)); 	
	fread(result, sizeof(char), fsize, f);	
	fclose(f);

        stripWhitespaces(result,true);
	
	if(strlen(result)==0)	{
		if(_debug) {
			cout << "MAC arp command returned nothing: "<< (char*)&command  <<"\n";
		}

		free(result);
	 return NULL;
	}
	
	for (hits=0,i=0;i<strlen(result);i++)	
		if (result[i]==':') hits++;
	
	if (hits!=5) {
		if(_debug) {
			cout << "Mac resolution with ARP returned ("<<result<<") which seems not to be a valid MAC address\n";
		}
		free(result);
	 return NULL;		
	}

	smac = new MAC(result);
	free(result);

 return smac;
}


/**
 * Gets the Portlabel of the a switch which passed a packet which had the specified MAC Address
 *  
 * @param pSwitch the switch which should be used for looked up
 * @return returns the label of a port
 */

char *  snmpc::getPortLabel(networkswitch * pSwitch, MAC * pMAC)	{
	char * port;
	int tmp;
	
	tmp = getPortIFIDX(pSwitch, pMAC);
	if (tmp<0) return NULL;

	// Transform to string
	port = getIFlabel(pSwitch, tmp);

 return port;	
}


/**
 * Gets the Port interface index of the a switch which passed a packet which had the specified MAC Address
 * 
 * @param pSwitch the switch which should be used for looked up
 * @return returns the an interface index as int
 */

int  snmpc::getPortIFIDX(networkswitch * pSwitch, MAC * pMAC)	{
	int	tmp	= 0;
		
	// Get internal bridge port of switch
	tmp = getBridgePort(pSwitch, pMAC);
	if (tmp<0) return -1;
	
	// Transform to Interface index
	tmp = getIFindex(pSwitch, tmp);

	if(_debug) {
		cout << "SNMP: Querying switch (" << pSwitch->getIP()->toString() << ") for MAC (" << pMAC->toString() <<") with resulting IFindex (" << tmp << ")\n";
	}

 return tmp;
}

/**
 * Gets all Interface Indexes from the specified switch
 * 
 * @param pSwtich is the switch which should be asked
 * @return returns a list of the interface indicies which are available on that switch
 */

char * snmpc::getIFIndexesFromSwitch(networkswitch * pSwitch)	{
 	char * tmp = execute(tree->getConfig()->snmpwalk(), pSwitch, ".1.3.6.1.2.1.2.2.1.1");

 	if (tmp==NULL)	{
		cout << "Could not load Interface Indexes from snmp from switch (" << pSwitch->getIP()->toString()<<", "<< pSwitch->getAlias()  << ")\n";
	 return NULL;
	}

  return tmp;
}		

/**
 * Loads the description of the specified switch
 * 
  * @param pSwtich is the switch which should be asked
  * @return returns a string description of the switch
 */

char * snmpc::loadDescription(networkswitch * pSwitch)	 {
 	char * tmp = execute(tree->getConfig()->snmpget(), pSwitch, ".1.3.6.1.2.1.1.1.0");

 	if (tmp==NULL)	{
		cout << "Could not load Description from snmp from switch (" << pSwitch->getIP()->toString()<<", "<< pSwitch->getAlias()  << ")\n";
	 return NULL;
	}

  return tmp;

}









