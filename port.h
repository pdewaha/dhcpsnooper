#ifndef PORT_H_
#define PORT_H_


#include <stdio.h>

#include "networkcomponent.h"
#include "linkedlist.h"
#include "string.h"

class port
{
private:
	char * ID;
	int ifidx;
	bool redundant;
	networkcomponent * owner;
	linkedlist * conns;
	
public:
	port(networkcomponent * pOwner, char * pID, int pIFIDX, networkcomponent * pPortConnection=NULL);
	virtual ~port();

	// ------------------
	//networkcomponent * getPort()		{ return portconnection;		}	
	bool appendConnection 	(networkcomponent * pConnection);
	bool hasConnection(networkcomponent * pConn)	{	return conns->hasEntry(pConn);	}
	bool hasConnections()							{	return conns->count()>0;		}
	networkcomponent * getFirstConnection()			{	return conns->getNum(0);		}	
	void dump(bool pDeadstoo);
	networkcomponent * findByIP(networkip * pIP);	
	bool DHCPDOutput(FILE * f);
	bool isUplink();
	
		
	
	bool is (char * pID)				{ return strcmp(ID,pID)==0;		}
	bool is (int pIFIDX)				{ return getIFIDX()==pIFIDX;	}
	char * getID()						{ return ID;					}
	int getIFIDX()						{ return ifidx;					}
	bool isRedundant	()				{ return redundant;				}
	void setRedundant	(bool pVal)		{ redundant = pVal;				}
	networkcomponent * getNum(int i)	{ return conns->getNum(i);		}

};

#endif /*PORT_H_*/
