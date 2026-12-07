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


#include "nettreeheaders.h"

nettree 	* tree;
bool _debug;
bool _profile;

/**
 * Main function, where every starts 
 */

int main(int argc, char *argv[])	{
	profiler  *meas	= new profiler();
	tree 			= new nettree();
	_debug			= false;
	_profile 		= false;

	// -- Argueing with arguments ;) -----------------------------------------------------------------------
	
	int c;
 	while ((c = getopt (argc, argv, "q:tpdl")) != -1)
 		switch (c)	{
           case 'q':	{
				cout << "Querying switch " << optarg <<"\n";
                                tree->loadBaseConfig("base.conf");				
					networkswitch * tmp 	= new networkswitch(NULL);
					networkip * ip		= new networkip(optarg);
					tmp->setIP(ip);
					tmp->setAlias(optarg);
					tmp->setSNMPConfig("-v1 -c public");
					meas->reset();			
					if (tmp->loadYourDescription()) tmp->dumpYourDescription();
					if (_profile)	{
						cout << "Description loading took " << meas->getTotalRuntime() << " seconds\n";					
					}
					cout <<"\n\n";

					meas->reset();					
					if (tmp->loadYourPorts()) 	tmp->dumpYourPorts();
					if (_profile)	{
						cout << "Port loading took " << meas->getTotalRuntime() << " seconds\n";					
					}
					
					delete tmp;
					delete ip;
				exit(0);
             break;}
           case 't':	{
				cout << "Printing topology\n";
				
				tree->loadBaseConfig("base.conf");
				tree->loadTopologyConfig("topology.conf");
				tree->loadIPSchemeConfig("ipscheme.conf");
				tree->getROOT()->dump();
				
				exit(0);
             break;
             }
           case 'p':	{
				cout << "Printing complete tree structure\n";
								
				tree->loadBaseConfig("base.conf");
				tree->loadTopologyConfig("topology.conf");
				tree->loadIPSchemeConfig("ipscheme.conf");
				tree->getROOT()->dump(true);
								
				exit(0);
             break;
             }
           case 'd':	{
           		cout << "Debugging mode enabled\n";
           		_debug 	 = true;
           		_profile = true;
           	break;
           }
           
           case 'l':	{
           		cout << "Querytime profiling enabled\n";
           		_profile = true;
           	break;           	
           }
           default:	{
             	cout << "Allowed Parameters:\n";
             	cout << "\t-q <IP OF SWITCH>   # Displays general and interface information about switch\n";
             	cout << "\t-t                  # Displays the topology structure specified in the configs\n";
				cout << "\t-p                  # Displays the complete tree structure specified in the configs\n";
				cout << "\t-d                  # Debug mode, lots of output\n";				
				cout << "\t-l                  # Show time usage for snmp queries\n";				
             	cout << "\n";
             	exit(0);
            break;
           }
		}

	// -- Let the show begin--------------------------------------------------------------------------------	

	tree->loadBaseConfig		("base.conf");
	tree->loadTopologyConfig	("topology.conf");
	tree->loadIPSchemeConfig	("ipscheme.conf");
	
	if (tree->init()==true)	
		tree->runDaemon();
	else
		cout << "Error during initialization of daemon\n";
		
	delete tree;
	
 return 0;		
}
