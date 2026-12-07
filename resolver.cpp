#include "resolver.h"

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
extern bool _profile;


/**
 * Constructor 
 * 
 * @param pTree specifies the root of the logical tree structure
 * @param pDhcpd a reference to the dhcpproxy in the tree structure
 * @param pMode the mode the resolver is working in
 */

resolver::resolver(networkswitch * pTree, host * pDhcpd,  char pMode)
{
	setTree(pTree);
	setMode(pMode);
	setDhcpd(pDhcpd);
	snmp = new snmpc();
	srand(time(0));
	meas = new profiler();
}
/**
 * Destructor 
 */

resolver::~resolver()
{
}

/**
 * Sets the dhcpd proxy, this is a host object and indicates where this
 * programm is located in the tree structure. This is needed to know where
 * to start iterating the tree
 * 
 * @param pDhcpd a reference to the dhcpproxy in the tree structure
 * @return returns true on success  
 */

bool resolver::setDhcpd(host * pDhcpd)	{
	dhcpd = pDhcpd;
	
 return true;
}

/**
 * Sets the resolv mode, there is only one, the real one. 
 * There was a random mode implemented for debugging purpose which has been removed
 * 
 * @param pMode the mode the resolver is working in
 * @return returns true on success 
 */

bool resolver::setMode(char pMode)	{
	mode = pMode;
	
 return true;
}

/**
 * Sets the local tree variable to the main tree
 * 
 * @param pTree the root of the logical tree structure
 * @return returns true on success  
 */

bool resolver::setTree(networkswitch * pTree)	{
	tree = pTree;
	
 return true;
}

/**
 * Starts the resolvation of a MAC to an IP Address.
 * This method iterates the tree by looking up the paths
 * a packet with that MAC took. It starts iterating from the
 * specified networkswitch
 * 
 * @param pMAC the mac address of the orginating host
 * @param pStart switch where the resolver should begin to search for the host
 * @return returns a host which has been found for the specific MAC or NULL
 */


host * resolver::resolveMACFrom(MAC * pMAC, networkswitch * pStart)	{
	networkswitch 	* tmp	= pStart;
	bool seek				= true;	
	host 			* target;
	
	meas->reset();
	if(_profile) {	
		cout <<  pMAC->toString() << "> Resetting timer for this lookup\n";
	}						

	//----------------------------------------------------------------------------------------------------------
	switch(mode)		{
		case RESOLVER_MODE_SNMP	:	{
			if(_debug) {	
				cout << "Should resolve " << pMAC->toString() << " in snmp Mode\n";
			}						
						
			int ifidx = -1;
			
			do	{
				
				ifidx = snmp->getPortIFIDX(tmp, pMAC);
				if (ifidx==-1) {
					if(_debug) {
						cout << "Could not get Interface Index for MAC ("<< pMAC->toString() <<") on switch ("<< tmp->getAlias() <<")\n";
					}
				 return NULL;
				}

				if(_profile) {
					cout <<  pMAC->toString() << "> Quering switch (" << tmp->getAlias() <<") took " << meas->getRuntimeFromLastAsk() << " seconds\n";
				}					

				
				if (tmp->getPort(ifidx)==NULL)	{
					if(_debug) {
						cout << "No such port with IFIndex (" << ifidx << ") on switch ("<< tmp->getAlias() <<")\n";
					} 
				 return NULL;
				}
				
				if (!tmp->getPort(ifidx)->hasConnections())	{
					if(_debug) {
						cout << "Nothing configured for IFIndex (" << ifidx << "," << tmp->getPort(ifidx)->getID() << ") on switch ("<< tmp->getAlias() <<")\n";
					} 
				 return NULL;
				}
				
				if (tmp->getPort(ifidx)->getFirstConnection()->isType(NC_SWITCH))	 {
					if(_debug) {
						cout << "Resolver following link (" << tmp->getPort(ifidx)->getID() << ") on switch (" << tmp->getAlias() <<")\n";
					}

					tmp = (networkswitch *) tmp->getPort(ifidx)->getFirstConnection();
				}	else	{
					if (tmp->getPort(ifidx)->getFirstConnection()->isType(NC_HOST))	{	
						target	= (host *) tmp->getPort(ifidx)->getFirstConnection(); 
						seek 	= false;
					}	else	{
						return NULL;		
					}	
				} 		

			} while (seek);

			if(_profile) {
				cout << pMAC->toString() << "> Total query time, including all asked switches was about " << meas->getTotalRuntime() << " seconds\n";
			}					

		 break;			
		}
		
		//----------------------------------------------------------------------------------------------------------
		
	}
	
	
	if (target==NULL)	{
		if(_debug) {
			cout << "SNMP: Could not find target\n";										
		}				
	}
 return target;
}


/**
 * Resolves the MAC using the switch of the dhcpd proxy as startpoint,
 * this is called when a packet arrived as broadcast.
 * 
 * @param pMAC the mac address of the orginating host
 * @return returns the host which has been resolved or NULL
 */

host * resolver::resolveMAC(MAC * pMAC)	{
	if(_debug) {
		cout << "Resolving information for this packet, begining at DHCP Master Switch\n";
	} 
	if (dhcpd) 
	    return resolveMACFrom(pMAC, (networkswitch *) dhcpd->getParent());
        else
            return NULL;
}


/**
 * Resolves the MAC using the switch of the given gateway,
 * this is called when a packet arrived through a relayer.
 * 
 * @param pMAC the mac of the orginating host
 * @param pGW the gateway (switch) we start to lookup, begin the resolv process
 * @return returns the host which has been resolved or NULL
 */

host * resolver::resolveMACFromGW(MAC * pMAC, struct in_addr * pGW)	{
    networkip * tmpip = new networkip(pGW);  
    networkswitch * tmpswitch;
        
	if(_debug) {
		cout << "Resolving information for this packet, begining at specified GW Address " <<  tmpip->toString() <<"\n";
	} 

	if (tree->getIP()->is(tmpip)) 
	  tmpswitch = tree;
	else
	  tmpswitch = (networkswitch *) tree->findByIP(tmpip);
	
	if (tmpswitch==NULL)	{
		if(_debug) {
			cout << "Could not find GW in tree structure " << tmpip->toString() <<"\n"; 
		}		
		delete tmpip;
	 return NULL;
	}	else	{
		delete tmpip;
	 return resolveMACFrom(pMAC, tmpswitch);
	}
}


































