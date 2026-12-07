#include "dhcpd.h"
#include "networkswitch.h"

extern bool _debug;

/**
 * Constructor
 * 
 * @param pParent Takes its parent switch as Parameter
 */

dhcpd::dhcpd(networkcomponent * pParent) : host(pParent)
{
	ObjectType = NC_DHCPD;
}
/**
 * Destructor
 */

dhcpd::~dhcpd()
{
}

/**
 * This method prints information about the current
 * dhcp object. This method is being invoked during
 * the tree traversal, where every object prints information
 * out.
 * 
 * @param pDeadsToo Senseless here
 */

void dhcpd::dump(bool pDeadsToo)	{
	int i, depth = getDepth();	
	
	for (i=0;i<(depth*2);i++) cout <<"       ";
	
	cout<<"|---";		
	cout << (isRoot() ? "N/A" : ( (networkswitch *) getParent())->getPortForConnection(this)) <<" DHCPD("<<getIP()->toString()<<") <<<<<<\n";;
}

