#ifndef SNOOP82_H_
#define SNOOP82_H_

#include "dhcpstruct.h"
#include "MAC.h"

/**
 * This class handles dhcp packets. It inserts Option 82
 * or removes the Option. This class gets the packets from
 * the relayer, after analyzing it will use the resolver to
 * determine the source of the Packet. These information will
 * be used to construct the Option 82. 
 */
class snoop82
{
private:

/// Reference to the packet received from net
	struct dhcp_packet_with_opts * p;
	
/// Length of the dhcp packet
	int plen;
	
/// o82 Data structure used to fill and to copy into the packet
	struct o82 o82data;
	
/// MAC address of the sender of the actual dhcp packet
	MAC * hwsource;
	
/// Evaluated Interface index of the current packet sender	
	int ifindex;
	
/// Evaluated Switch of the current packet sender
	MAC * switchmac;
	
/// Contains the gateway address through which we received the dhcp packet, not used for broadcastet packets
	struct in_addr * gwaddr;
	
public:
	snoop82();
	bool removeOption82	(struct dhcp_packet_with_opts * pPacket, int pLen);
	bool handlePacket	(struct dhcp_packet_with_opts * pPacket, int plen , struct in_addr * pGW);
	bool handleOptions	();
	bool insertOption82(int pPos);
		
	virtual ~snoop82();
};

#endif /*SNOOP82_H_*/
