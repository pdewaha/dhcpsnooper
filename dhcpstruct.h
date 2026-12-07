#ifndef DHCPSTRUCT_H_
#define DHCPSTRUCT_H_

#include <linux/netfilter.h>
#include <linux/ip.h>
#include <linux/udp.h>
#include <linux/tcp.h>
#include <grp.h>
#include <netdb.h>
#include <linux/types.h>
#include <linux/capability.h>
#include <sys/prctl.h>
#include <net/if_arp.h>

#define DHCP_CHADDR_MAX  16
#define DHCP_SERVER_PORT 67
#define DHCP_CLIENT_PORT 68
#define BOOTREQUEST      1
#define BOOTREPLY        2
#define MAGICCOOKIE 0x63825363
#define OPTION82LEN sizeof(struct o82)
 

struct o82 
{
	__u8	op;
	__u8	len;

	__u8 	cidop;
	__u8 	cidlen;
	__u8  	cidiphint[4];	
	__u8    cidifindex[4];	
	
        __u8  	ridop;
	__u8 	ridlen;
	__u8	ridstuff[2];	
	__u8  	ridswitchaddr[6];
};


struct dhcp_packet {
	unsigned char op, htype, hlen, hops;
	unsigned int xid;
	unsigned short secs, flags;
	struct in_addr ciaddr, yiaddr, siaddr, giaddr;
	unsigned char chaddr[DHCP_CHADDR_MAX], sname[64], file[128];
};

struct dhcp_packet_with_opts{
	struct dhcp_packet header;
	unsigned long cookie;
  	unsigned char options[312];
};


 struct bootphdr
 {
     __u8     op;         ///< Message op-code / message type
     __u8     htype;      ///< Hardware address type   (Ethernet=1)
     __u8     hlen;       ///< Hardware address length (Ethernet=6 byte MAC addr)
     __u8     hops;       ///< hop count (client set to zero)
     __u32    xid;        ///< Transaction ID (randomly chosen by client, must remain same)
     __u16    secs;       ///< Seconds elapsed since DHCP negotiation began (filled by client)
     __u16    flags;      ///< Flags
     __u32    ciaddr;     ///< Client IP address (filled only if already bound, renewing, or rebinding)
     __u32    yiaddr;     ///< 'Your' IP address (client)
     __u32    siaddr;     ///< Server IP address
     __u32    giaddr;     ///< Gateway IP address
     __u8     chaddr[16]; ///< Client Hardware Address
     __u8     sname[64];  ///< Server Host Name
     __u8     file[128];  ///< Boot file name (null-term string)
};
 


#define BOOTP_HEADER_LEN        236 ///< length of BOOTP header not including options


#define BOOTP_OP_BOOTREQUEST    1   ///< BOOTP Request operation (message from client to server)
#define BOOTP_OP_BOOTREPLY      2   ///< BOOTP Reply operation (message from server to client)


#define BOOTP_HTYPE_ETHERNET    1
#define BOOTP_HLEN_ETHERNET     6

struct dhcphdr
{
     struct bootphdr bootp;    ///< BOOTP header
     __u32    cookie;             ///< magic cookie value
     __u8     options[];          ///< DHCP options
};


#define DHCP_HEADER_LEN         240 ///< length of DHCP header not including options


#define DHCP_UDP_SERVER_PORT    67  ///< UDP port where DHCP requests should be sent
#define DHCP_UDP_CLIENT_PORT    68  ///< UDP port clients will receive DHCP replies

 
#define DHCP_OPT_PAD            0   ///< token padding value (make be skipped)
#define DHCP_OPT_NETMASK        1   ///< subnet mask client should use (4 byte mask)
#define DHCP_OPT_ROUTERS        3   ///< routers client should use (IP addr list)
#define DHCP_OPT_TIMESERVERS    4   ///< time servers client should use (IP addr list)
#define DHCP_OPT_NAMESERVERS    5   ///< name servers client should use (IP addr list)
#define DHCP_OPT_DNSSERVERS     6   ///< DNS servers client should use (IP addr list)
#define DHCP_OPT_HOSTNAME       12  ///< host name client should use (string)
#define DHCP_OPT_DOMAINNAME     15  ///< domain name client should use (string)
#define DHCP_OPT_REQUESTEDIP    50  ///< IP address requested by client (IP address)
#define DHCP_OPT_LEASETIME      51  ///< DHCP Lease Time (uint32 seconds)
#define DHCP_OPT_DHCPMSGTYPE    53  ///< DHCP message type (1 byte)
#define DHCP_OPT_SERVERID       54  ///< Server Identifier (IP address)
#define DHCP_OPT_PARAMREQLIST   55  ///< Paramerter Request List (n OPT codes)
#define DHCP_OPT_RENEWALTIME    58  ///< DHCP Lease Renewal Time (uint32 seconds)
#define DHCP_OPT_REBINDTIME     59  ///< DHCP Lease Rebinding Time (uint32 seconds)
#define DHCP_OPT_AGENT 	   		82  ///< DHCP Lease Rebinding Time (uint32 seconds)
#define DHCP_OPT_END            255 ///< token end value (marks end of options list)

#define DHCP_MSG_DHCPDISCOVER   1   ///< DISCOVER is broadcast by client to solicit OFFER from any/all DHCP servers.
#define DHCP_MSG_DHCPOFFER      2   ///< OFFER(s) are made to client by server to offer IP address and config info.
#define DHCP_MSG_DHCPREQUEST    3   ///< REQUEST is made my client in response to best/favorite OFFER message.
#define DHCP_MSG_DHCPDECLINE    4   ///< DECLINE may be sent by client to server to indicate IP already in use.
#define DHCP_MSG_DHCPACK        5   ///< ACK is sent to client by server in confirmation of REQUEST, contains config and IP.
#define DHCP_MSG_DHCPNAK        6   ///< NAK is sent to client by server to indicate problem with REQUEST.
#define DHCP_MSG_DHCPRELEASE    7   ///< RELEASE is sent by client to server to relinquish DHCP lease on IP address, etc.
#define DHCP_MSG_DHCPINFORM     8   ///< INFORM is sent by client to server to request config info, IP address configured locally.




#endif /*DHCPSTRUCT_H_*/
