#ifndef HOST_H_
#define HOST_H_

#include "networkcomponent.h"

/**
 * The host class represents a host with
 * an IP Address in the logical tree structure.
 */ 
class host : public networkcomponent
{
public:
	host(networkcomponent * pParent);
	virtual ~host();


	void dump(bool pDeadsToo = false);
};

#endif /*HOST_H_*/
