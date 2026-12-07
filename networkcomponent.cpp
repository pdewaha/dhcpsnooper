#include "networkcomponent.h"
#include "networkswitch.h"
#include "MAC.h"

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
 * @param Needs the parent component, if there is no parent, then use NULL 
 */

networkcomponent::networkcomponent(networkcomponent * pParent)
{
	parent = pParent;
	descriptions[NC_HOST]	= "Host";
	descriptions[NC_SWITCH] = "Switch";
	descriptions[NC_DHCPD]	= "Dhcpserver";
	IP 						= new networkip();
	mymac 					= NULL;
}
/**
 * Destructor
 */

networkcomponent::~networkcomponent()
{
	delete IP;
	if (mymac!=NULL) delete mymac;	
}

/**
 * Prints information about the local network component, like its depth, its parent etc
 *  
 */

void networkcomponent::printInfos()	{
	networkswitch * tmp;
	
	cout << "I am " << getTypeAsString() <<" with IP: " << getIP()->toString() << " and depth in tree: " << getDepth()<<"\n";

	if (this->isRoot())	{
		cout << "I have no parents, i am root\n";
	 return;
	}
	
	cout << "I have following parents (first parents listed first): ";
	tmp = (networkswitch *) this->getParent();
	cout << tmp->getTypeAsString()<< "(" << tmp->getAlias()<< ")" << "\t";

	while (!tmp->isRoot())	{
		tmp = (networkswitch *)tmp->getParent();		
		cout << tmp->getTypeAsString()<< "(" << tmp->getAlias()<< ")" << "\t";
	}	
	cout << "\n";
 
}

/**
 * Iterates through his parent to the top to determine the depth of the current component
 * 
 * @return Returns the Depth of the actual component in the tree. 
 */

int networkcomponent::getDepth()
{
	networkcomponent * tmp = this;
	int	i=0;
	
	while (!tmp->isRoot()) {
		tmp=tmp->getParent();
		i++;
	}
 return i;
}

/**
 * Dumps information about the current component, this function won't be called as it is
 * overriden by the specialized classes 
 */

void networkcomponent::dump(bool pDeadsToo)	{
}

/**
 * Returns the type of the actual component like: switch, host or dhcp.. 
 */
char * networkcomponent::getTypeAsString()	{
 return descriptions[getType()];
}










