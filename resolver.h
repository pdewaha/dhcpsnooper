#ifndef RESOLVER_H_
#define RESOLVER_H_

#include "MAC.h"
#include "networkip.h"
#include "networkswitch.h"
#include "host.h"
#include "snmpc.h"
#include "profiler.h"


const char RESOLVER_MODE_SNMP	= 'A';
const char RESOLVER_MODE_RAND	= 'B';

/**
 * The resolver is a tool to walk the tree structure
 * of the network. It is looking up the source of a
 * MAC address. It uses the logical tree structure and
 * traverses from one switch to another until end is reached.
 *  
 */
class resolver
{
private:
/// The mode the resolver is actually operating in
	char mode;
	
/// SNMPC object used for the snmp queries
	snmpc * snmp;
	
/// The root of the logical tree structure
	networkswitch * tree;
	
/// Reference to the dhcpd host located in the tree structure
	host * dhcpd;
	
/// Profiler used to measure time consumption during snmp queries
	profiler * meas;
	
/// The snmpget path	
	char * snmpget;
public:
	resolver(networkswitch * pTree, host * pDhcpd,  char pMode);
	virtual ~resolver();
	
	bool setDhcpd(host * pDhcpd);
	bool setMode(char pMode);
	bool setTree(networkswitch * pTree);	
	host * resolveMAC(MAC * pMAC);
	host * resolveMACFrom(MAC * pMAC, networkswitch * pStart);
	host * resolveMACFromGW(MAC * pMAC, struct in_addr * pGW);

	void setsnmpget(char * pString)	{	snmpget = pString;	}
};

#endif /*RESOLVER_H_*/
