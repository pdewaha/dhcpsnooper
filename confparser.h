#ifndef CONFPARSER_H_
#define CONFPARSER_H_

#include "networkip.h"
#include "networkswitch.h"

#define MAXTOKENS 200

/**
 *	Confparser used to parse configuration files an
 *	and publish the settings to the other class and 
 * 	components
 */
class confparser
{
private:


	/// String where the complete "actual" config file is stored in, this point is leaved as is
	char * config;
	
	/// Pointer to the config file, this is used to walk through the string
	char * workcopy;
	
	/// Points to the config file, is changed during work, points to the start of the last token
	char * last;
	
	/// Token Memory, where the single tokens are stored in
	char * tokens[MAXTOKENS];
	
	/// Special TOKEN Symbol to specify the start of a switch declaration
	char * RECSTART;
	
	/// Special TOKEN Symbol to specify the stop of a switch declaration	
	char * RECSTOP;	
	
	/// Path to snmpget read in from config files
	char * snmpgetpath;
	
	/// Path to snmpwalk read in from config files
	char * snmpwalkpath;
	
	/// The dhcpd config path read in from config files
	char * dhcpdconfpath;
	
	/// The Listen interface read in from config files
	char * listenif;

	/// Dhcprelay IP Address read in from the config files
	networkip * dhcprelayip;
	
	/// Dhcpserver IP Address read in from the config files
	networkip * dhcpserverip;
	
	/// the root of the logical tree structure
	networkswitch * treeroot;

	/// Amount of tokens in tokenmemory	
	int tokenslen;
	
	/// Actual token 
	int token;

	int findpos(char * pString, char pChar);

public:
	confparser();
	virtual ~confparser();	
	void reset();
	
	bool loadConfig(char * pFile);	
	bool buildTopologyList();	
	
	bool eatDHCPDConfPath();
	bool eatDhcpServerIP();
	bool eatDhcpRelayIP();
	bool eatListenIF();	
	bool eatSnmpget();
	bool eatSnmpwalk();	
	bool eatString(char * pString);
	bool eatConfig();	
	bool eatIpScheme();
	bool eatTopology();
	
	char * getTilLineEnding();


	networkswitch * eatTree();
	networkswitch * eatSwitch(networkswitch * pParent);
	void dumpTokens();
	bool generateDHCPDOutput();

	char			* getListenIF()			{ return listenif;			}
	char	 		* getDHCPDConfPath()	{ return dhcpdconfpath;		}	
	networkip 		* getDHCPServerIP()		{ return dhcpserverip;		}
	networkip 		* getDHCPRelayIP()		{ return dhcprelayip;		}	
	networkswitch 	* getROOT()				{ return treeroot;			}
	char			* snmpget()				{ return snmpgetpath;		}
	char			* snmpwalk()			{ return snmpwalkpath;		}	
};
#endif /*CONFPARSER_H_*/
