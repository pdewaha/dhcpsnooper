#include "snoop82.h"
#include "nettree.h"
#include "host.h"

extern nettree * tree;

extern bool _debug;

/**
 * Constructor
 */

snoop82::snoop82()
{
	o82data.op 			= (unsigned char)82;
	o82data.len 			= (unsigned char)sizeof(struct o82)-2; //cid=8 rid=10
	o82data.cidop 			= (unsigned char)1;
	o82data.cidlen			= (unsigned char)8;
	o82data.ridop 			= (unsigned char)2;
	o82data.ridlen 			= (unsigned char)8;
}
/**
 * Destructor
 */

snoop82::~snoop82()
{
}

/**
 * Removes the options 82 from the specified packet, it simply overwrites the Option82 tag
 * with the END TAG, an fills the rest up with zerobytes
 * 
 * @param pPacket reference to dhcp packet structure
 * @param pLen the length of the dhcp packet
 * @return returns true on success
 */


bool snoop82::removeOption82(struct dhcp_packet_with_opts * pPacket, int pLen)	{
	p 		= pPacket;
	plen	= pLen;	
	int pos = 0, len = 0;
	
	if (ntohl(p->cookie)!=MAGICCOOKIE )	{
		cout << "DHCP Packet received with not suitable magic cookie " << p->cookie  <<"  , ignoring and passing it\n";
	 return false;		
	}
	
	while (p->options[pos]!=DHCP_OPT_END && (pos < plen))	{
	
		if ((int) p->options[pos] == DHCP_OPT_AGENT)	{
			if(_debug) {
				cout << "Removing option 82 from position "<<pos<<"\n";
			}

			p->options[pos] = DHCP_OPT_END;
			continue;
		}
		
		if (p->options[pos]==DHCP_OPT_PAD) {	
			pos++;
			continue;
		}			
		
		len = p->options[pos+1];					
		pos +=len+2;	
	}

	for (;pos<plen;pos++) p->options[pos]=DHCP_OPT_PAD;
	
 return true;
}

/**
 * Handles a boot request packet, it checks whether the packet is valid an than passes
 * it to other methods analyzing the packet for option 82
 * 
 * @param pPacket reference to dhcp packet structure
 * @param pLen the length of the dhcp packet
 * @param pGW internet address of the gateway which send the packed to us 
 * @return returns true on success
 */

bool snoop82::handlePacket(struct dhcp_packet_with_opts * pPacket, int pLen, struct in_addr * pGW)	{
	char tmp[100];
	p 	= pPacket;
	plen	= pLen;
	gwaddr	= pGW;

	if ((p->header.htype!=BOOTP_HTYPE_ETHERNET) || (p->header.hlen!=BOOTP_HLEN_ETHERNET))	{
		cout << "DHCP Packet seems not to be coming from an ethernet NIC, ignoring and passing it through\n";
	 return false;
	}

	
	sprintf((char*)&tmp, "%x:%x:%x:%x:%x:%x", p->header.chaddr[0],p->header.chaddr[1],p->header.chaddr[2],p->header.chaddr[3],p->header.chaddr[4],p->header.chaddr[5]);
	hwsource = new MAC((char*)&tmp);
	
	if (ntohl(p->cookie)!=MAGICCOOKIE )	{
		cout << "DHCP Packet received with not suitable magic cookie " << p->cookie  <<"  , ignoring and passing it\n";
	 return false;		
	}

	
	if(_debug) {
		cout << "Would snoop on Packet\n";
	}
	
	// ------------------------------------------------------------------

	if (handleOptions()==false)	{		
		delete hwsource;
	 return false;
	}

	// ------------------------------------------------------------------
	delete hwsource;

 return true;
}


/**
 * Handles the options, this method traverses the options field to find out what
 * options are contained and whether the option 82 already exists. If it already
 * exists, it is being removed.
 * 
 * @return returns true on success
 */

bool snoop82::handleOptions()	{
	int pos = 0, len = 0;

	while (p->options[pos]!=DHCP_OPT_END && (pos < plen))	{
		if(_debug) {
			cout << "Found OPTION " << (int) p->options[pos] <<" in dhcp packet\n";
		}
		
		if ((int) p->options[pos] == DHCP_OPT_AGENT)	{
			if(_debug) {
				cout << "Removing option 82\n";
			}

			p->options[pos] = DHCP_OPT_END;
			continue;
		}
		
		if (p->options[pos]==DHCP_OPT_PAD) {
			pos++;
			continue;
		}			
				
		len = p->options[pos+1];					
		pos +=len+2;				 
	}
	if (p->options[pos]==DHCP_OPT_END)	{
		return insertOption82(pos); 
	}	else
		return false;
	
 return true;
}

/**
 * Inserts the options 82 datafield into the packet. This method
 * finds out the needed data by using the resolver to find out the
 * source path of the packet
 * 
 * @param pPos int which specifies the place of the packet where the option82 should be inserted
 * @return returns true on success
 */


bool snoop82::insertOption82(int pPos)	{
	host 	* tmp = NULL;
	__u32 	* ul;
	
	if(_debug) {
		cout << "Inserting Option82 at position " << pPos <<"\n"; 
	}
	
	
	//------------------------------------------------------------
	//---- Resolve information

	if (gwaddr->s_addr)
		tmp = tree->getResolver()->resolveMACFromGW(hwsource, gwaddr);
	else
		tmp = tree->getResolver()->resolveMAC(hwsource);
	if (tmp == NULL) {
		cout << "Could no resolve Host for MAC " << hwsource->toString()<< "\n";
	 return false;
	}
	switchmac 	= ((networkswitch *)tmp->getParent())->getMAC();
	ifindex		= ((networkswitch *)tmp->getParent())->getIFIdxForConnection(tmp); 
	
	if(_debug) {
		cout << "For host with MAC " << hwsource->toString() <<", found out mother Switch MAC: " << switchmac->toString() << " and Interface Index " << ifindex <<", would give IP " << tmp->getIP()->toString() <<"\n"; 
	}
	
	if (ifindex<0) return false;

	//------------------------------------------------------------
	//---- Fill in information
	
	memcpy ((void*)&o82data.ridswitchaddr, switchmac->toBin(),6);
	ul = (__u32*) &o82data.cidifindex[0];
	*ul = htonl(ifindex);
	memcpy((void*)&o82data.cidiphint, tmp->getIP()->toBin(), 4);
	//------------------------------------------------------------	
	
	memcpy((void*)&p->options[pPos], &o82data, OPTION82LEN);
	p->options[pPos+OPTION82LEN]=DHCP_OPT_END;			
	
 return true;
}



































































