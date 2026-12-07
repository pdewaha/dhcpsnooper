#ifndef NETWORKCOMPONENT_H_
#define NETWORKCOMPONENT_H_

const char NC_HOST 		= 1;
const char NC_SWITCH 	= 2;
const char NC_HUB 		= 3;
const char NC_DHCPD		= 4;


#include <stdlib.h> 
#include "MAC.h"
#include "networkip.h"

/**
 * This class is the very basic for all other network
 * components. It delivers basic functionality and 
 * stores basic information like IP address or Type of the
 * component.
 */
class networkcomponent
{
	
protected:
	/// Reference to the parent network component, e.g: could be a switch if this is a host
	networkcomponent * parent;
	
	/// Stores the type of object, e.g. NC_HOST, NC_SWITCH etc..
	char ObjectType;
	
	/// Stores the MAC of this network component
	MAC * mymac;
	
public:
	networkcomponent(networkcomponent * pParent);
	virtual ~networkcomponent();
	
	/// Stores the IP address of this network component
	networkip * IP;
	
	char * descriptions[10];	
    
	int getDepth();
	virtual void dump(bool pDeadsToo = false);
 	virtual void printInfos();
	char * getTypeAsString();
	 	
	bool setMAC(char *pMACString)	{ mymac = new MAC(pMACString);	}
	MAC * getMAC()					{ return mymac;					}
	bool setIP(networkip * pIP)		{ IP->setStringIP(pIP->getStringIP());	}
	networkip * getIP() 			{ return IP; 				}
	bool isRoot()					{ return getParent()==NULL;	}
	networkcomponent * getParent() 	{ return parent; 			}
	bool isType(char type)			{ return ObjectType==type;	}
	char getType()					{ return ObjectType;		}
	networkcomponent * getRoot()	{ return ((isRoot()) ? this : getParent()->getRoot()); }
};

#endif /*NETWORKCOMPONENT_H_*/
