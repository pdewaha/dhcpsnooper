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

#include "networkswitch.h"

extern bool _debug;

/**
 * Constructor
 * 
 * @param pParent Takes its parent switch as Parameter
 */

host::host(networkcomponent * pParent) : networkcomponent(pParent)
{
	ObjectType = NC_HOST;
}

/**
 * Destructor
 */
host::~host()
{
}

/**
 * This method prints information about the current
 * host object. This method is being invoked during
 * the tree traversal, where every object prints information
 * out.
 * 
 * @param pDeadsToo Senseless here
 */

void host::dump(bool pDeadsToo)	{
	int i, depth = getDepth();	
	for (i=0;i<(depth*2);i++) cout <<"       ";
	cout<<"|---";	
	
	cout << " HOST("<<getIP()->toString()<<"), \n";
}
