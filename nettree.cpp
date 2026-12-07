#include "nettree.h"
#include "confparser.h" 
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

extern bool _debug;

/**
 * Constructor 
 */

nettree::nettree()
{
	parser		 = new confparser();
	relayer		 = new relay();	
	ROOT		 = NULL;
	displayports = false;
}
/**
 * Destructor 
 */

nettree::~nettree()
{
	delete relayer;
	delete parser;
}

/**
 * Triggers confparser to load the base config
 * 
 * @param pConfig specifies the filepath to the base config 
 */

void nettree::loadBaseConfig(char * pConfig)	{

	parser->loadConfig(pConfig);	
	if (parser->eatConfig()==false)	{
		cout << "Could not load config, (Synax error?)\n";
		exit(3);
	}
}
/**
 * Triggers confparser to load the topology config
 * 
 * @param pConfig specifies the filepath to the topology config 
 */

void nettree::loadTopologyConfig(char * pConfig)	{	
	parser->loadConfig(pConfig);	
	if (parser->eatTopology()==false)	{
		cout << "Could not load topology config, (Synax error?)\n";
		exit(3);
	}
	
	ROOT = parser->getROOT();	
}
/**
 * Triggers confparser to load the IP Scheme config
 * 
 * @param pConfig specifies the filepath to the ip scheme config 
 */

void nettree::loadIPSchemeConfig(char * pConfig)	{	
	parser->loadConfig(pConfig);	
	if (parser->eatIpScheme()==false)	{
		cout << "Could not load ipscheme config, (Synax error?)\n";
		exit(3);
	}
}
/**
 * Initializes the programm, loads the Tree structure, locates the dhcp server,
 * generates the ISC DHCP config, starts the relayer etc.
 * 
 * @return Returns true on success
 */

bool nettree::init()	{	
	//--------------------------------------------
	if(_debug)	{
	  cout << "Generating ISC DHCPd output\n";
	}
        parser->generateDHCPDOutput();
        
    if (_debug)	{
    	cout << "Locating DHCPRelay in tree structure\n";
	}
        
	dhcprelay =  locateDHCPRelay(parser->getDHCPRelayIP());
	
	if (dhcprelay==NULL)	{
		cout << "WARNING: Could not find dhcpsnooper in specified tree structure, dhcpsnooper now only working in cooperation with other dhcp relay agents\n";
	}

	if(_debug) {
		if (dhcprelay) dhcprelay->printInfos();
	}

	//--------------------------------------------

    if(_debug)	{		
    	cout << "Initializing resolver engine\n";
	}
        
        resol = new resolver(ROOT, dhcprelay, 	RESOLVER_MODE_SNMP);
        resol->setsnmpget(parser->snmpget());
	//--------------------------------------------
	
	if(_debug) {
	  cout << "Initializing relayer subengine\n";
	}
	
	relayer->addServer(parser->getDHCPServerIP()->toString());
	relayer->addListenIF(parser->getListenIF());
		
	if (relayer->init()==false) return false;

	//--------------------------------------------
	
 return true;
}

/**
 * Starts a dump of the complete tree structure.
 * 
 * @param Specifies if the connection on switches without endings will be 
 * printed to 
 */
void nettree::dump(bool pDeadsToo)	{
	if (ROOT!=NULL) {
		cout << "\n";
		ROOT->dump(pDeadsToo);
		cout << "\n";
	} else
		cout << "Tree is empty";
	cout << "\n";
}

/**
 * Searches the complete tree structure for a given Networkcomponent which
 * has the specfied IP Address 
 * 
 * @param pIP Specifies which IP address should be looked for in the tree
 * @return Returns the networkcomponent which has the specified IP, or NULL if none found
 */

networkcomponent * nettree::findByIP(networkip * pIP)	{
 return  ROOT->findByIP(pIP);	
}

/**
 * Searches the tree structure for the dhcp proxy itself
 * 
 * @param pIP Specifies which IP address should be looked for in the tree 
* @return Returns the dhcprelay which has the specified IP, or NULL if none found
 */

dhcpd * nettree::locateDHCPRelay(networkip * pIP) {
	if(_debug)	{
	 	cout << "Trying to locate Dhcp Relay with IP " << pIP->toString() << " in tree\n";
	}
 return (dhcpd *) findByIP(pIP);
}

/**
 * Looks up an IP Address for a given Mac address
 * 
 * @param pMAC The Mac address for which we are looking for
 * @return Returns the IP for a given MAC address 
 */

networkip * nettree::getIPbyMAC(MAC * pMAC)	{
	host * tmp = resol->resolveMAC(pMAC);	
 return (tmp==NULL) ? NULL : tmp->getIP(); 
}	




















