#ifndef NETTREE_H_
#define NETTREE_H_

#include "MAC.h"
#include "networkip.h"
#include "networkswitch.h"
#include "confparser.h"
#include "resolver.h"
#include "host.h"
#include "relay.h"


/**
 * Nettree is main part of the application. It manages all relevant
 * Information and classes. It represents the top of the tree and 
 * delivers some tools to handle lookups in the tree etc.
 */
class nettree
{
private:
	/// Root of the logical tree structure
	networkswitch 	* ROOT;
	
	/// Reference to the dhcprelayer
	dhcpd			* dhcprelay;
	
	/// Parser Class which handles parsing and building of tree
	confparser		* parser;
	
	/// Resolver handling resolving MAC to AID and CID
	resolver 		* resol;
	
	/// The relayer which catches and forwards packets
	relay			* relayer;

	/// Whether to display the ports or not
	bool			displayports;

public:
	nettree();
	virtual ~nettree();

	void loadBaseConfig(char * pConfig);
	void loadTopologyConfig(char * pConfig);	
	void loadIPSchemeConfig(char * pConfig);	
	bool init();


	dhcpd * locateDHCPRelay (networkip * pIP);
	networkcomponent * findByIP(networkip * pIP);
	networkip * getIPbyMAC(MAC * pMAC);
	void dump(bool pDeadsToo = false);
	
	resolver * getResolver()	{ return resol;				}	
	confparser * getConfig()	{ return parser;			}
	networkswitch * getROOT()	{ return ROOT;				}	
	bool getDisplayPorts()		{ return displayports;		}
	void setDisplayPorts()		{ displayports=true;		}
	bool runDaemon()			{ return relayer->work();	}
};

#endif /*NETTREE_H_*/
