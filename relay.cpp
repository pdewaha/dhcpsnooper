#include "relay.h"

#include <iostream>
using namespace std;

extern bool _debug;

/**
 * Constructor 
 */

relay::relay()
{
	fd 			= -1;
	buf_size 	= sizeof(struct dhcp_packet_with_opts);
  	interfaces 	= NULL;
  	except 		= NULL;
  	ifaces 		= NULL;
  	servers 	= NULL;
  	debug 		= 0;
	snooper 	= new snoop82();

}

/**
 * Destructor 
 */

relay::~relay()
{
	delete snooper;
}


/**
 * Adds a DHCP Server to the local list of available DHCP Servers
 * 
 * @param pServer specifies the IP address as string for the dhcp server
 * @return returns true on success 
 */

bool relay::addServer(char * pServer) 	{	// DHCP Server or IP Address
	cout << "Relaying engine sending requests to server " << pServer<<"\n";
		
	struct namelist *nlist = (struct namelist *) malloc(sizeof(struct namelist));
	
	if (!nlist)	{
		cout << "Cannot get memory\n";
	 return false;
	}

	strncpy(nlist->name,	pServer, IF_NAMESIZE);
	strncpy(ifr.ifr_name,	pServer, IF_NAMESIZE);

	nlist->addr.s_addr = 0;

	//----------------------------------

	struct hostent *e = gethostbyname(pServer);
	if (!e)	{
	   	cout << "Cannot resolve DHCP Server name " << pServer <<"\n";
	 return false;
	}

	nlist->addr = *((struct in_addr *)e->h_addr);

	nlist->next = servers;
	servers = nlist;
	//----------------------------------
		
 return true;
}

/**
 * Adds a forward interface to the local list of interfaces
 * 
 * @param pIF specifies an interface as string
 * @return returns true on success 
 */

bool relay::addForwardIF(char * pIF)	{	// DCHP Requests are forwarded using broadcast to this interface
	cout << "Relaying engine broadcasting to interface " << pIF<<"\n";

	
	struct namelist *nlist = handleIF(pIF);
	if (nlist==NULL) return false;
	
	//----------------------------------
		
  	if (!(ifr.ifr_flags & IFF_BROADCAST))	{
		cout << "Interface " << pIF << " cannot broadcast\n";
	 return false;
	}

	nlist->next = servers;
	servers = nlist;
	//----------------------------------


 return true;		
}

/**
 * Adds an interface to the list of listen interfaces
 * 
 * @param pIF specifies an interface as string
 * @return returns true on success 
 */

bool relay::addListenIF(char * pIF)		{	// DHCP Requests are being taken from here
	cout << "Relaying engine listening on interface " << pIF<<"\n";

	struct namelist *nlist = handleIF(pIF);
	if (nlist==NULL) return false;
	
	//----------------------------------
	nlist->next = interfaces;
	interfaces = nlist;
	//----------------------------------

 return true;		
}

/**
 * Adds an interface on which packets should be ignored.
 * 
 * @param pIF specifies an interface as string
 * @return returns true on success 
 */

bool relay::addDeafIF(char * pIF)		{	// Don't treat Requests coming from this interface
	cout << "Relaying engine ignoring interface " << pIF<<"\n";
	
	struct namelist *nlist = handleIF(pIF);
	if (nlist==NULL) return false;

	//----------------------------------
	nlist->next = except;
	except = nlist;
	//----------------------------------
		
 return true;		

}	


/**
 * Handles the given interface
 * 
 * @param pIF specifies an interface as string
 * @return returns a struct for the given interface  
 */

struct namelist * relay::handleIF(char * pIF)		{	
	struct namelist *nlist = (struct namelist *) malloc(sizeof(struct namelist));
	
	if (!nlist)	{
		cout << "Cannot get memory\n";
	 return NULL;
	}
	
	strncpy(nlist->name,	pIF, IF_NAMESIZE);
	strncpy(ifr.ifr_name,	pIF, IF_NAMESIZE);

	nlist->addr.s_addr = 0;
	if (strlen(pIF) > IF_NAMESIZE)	{
		cout << "Interface name too long: " <<  pIF << "\n";
	 return NULL;
	}
	
  	if ((fd == -1 && (fd = socket(PF_INET, SOCK_DGRAM, 0)) == -1) ||	ioctl (fd, SIOCGIFFLAGS, &ifr) == -1)	{
		cout << "Bad interface "<<  pIF << ", " << strerror(errno) <<"\n";
 	 return NULL; 	 
    }

 return nlist;		
}

/**
 * Initializes the base of the relayer 
 * 
 * @return returns true on success
 */

bool relay::init()	{
  
	//-----------------------------------------

	if (!servers)	{
  		cout << "No destination specifed; give at least -s or -b option.\n" ;
      return false;
    }

  	if (!(packet = (struct dhcp_packet*) malloc(buf_size)))	{
  		cout << "Cannot allocate needed buffer for packets\n";
  	 return false;
  	}
  
  	if (fd == -1 && (fd = socket(PF_INET, SOCK_DGRAM, 0)) == -1)	{
      cout << "Cannot create socket\n";
  	 return false;
 	}
  
  	opt = 1;

  	if (setsockopt(fd, SOL_IP, IP_PKTINFO, &opt, sizeof(opt)) == -1 || setsockopt(fd, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt)) == -1)   {
		cout << "Cannot set options on DHCP socket";
   	 return false;
  	}
  
  	saddr.sin_family = AF_INET;
  	saddr.sin_port = htons(DHCP_SERVER_PORT);
  	saddr.sin_addr.s_addr = INADDR_ANY;

  	if (bind(fd, (struct sockaddr *)&saddr, sizeof(struct sockaddr_in)))	{
		cout << "Cannot bind to DHCP Server socket\n";
    return false;
  	}
  return true;	
}


// ----------------------------------------------------------------------------------------

/**
 * Endless loop, this method will never exit. It receives packets, both from clients and
 * servers and passes them to the appropiate methods.  
 */

bool relay::work()	{

    while (1) {

		msg.msg_control		= control_u.control;
		msg.msg_controllen 	= sizeof(control_u);
		msg.msg_name 		= &saddr;
		msg.msg_namelen 	= 0;
		msg.msg_iov 		= &iov;
		msg.msg_iovlen 		= 1;
		iov.iov_base 		= packet;
		iov.iov_len 		= buf_size;
	
		while (1) {
		    struct dhcp_packet *newbuf;
		    size_t newsz;
	
		    msg.msg_flags = 0;
		    while ((sz = recvmsg(fd, &msg, MSG_PEEK)) == -1 && errno == EINTR);
	
		    if (sz == -1) 																	break;
		    if (!(msg.msg_flags & MSG_TRUNC)					)							break;
		    if (!(newbuf = (dhcp_packet *)	realloc(packet, (newsz = buf_size + 300)))) 	break;
	
		    iov.iov_base 	= packet 	= newbuf;
		    iov.iov_len 	= buf_size 	= newsz;
		}
	
		while ((sz = recvmsg(fd, &msg, 0)) == -1 && errno == EINTR);
	
		if (msg.msg_flags & MSG_TRUNC) 						continue;
		if (sz < (ssize_t) (sizeof(struct dhcp_packet))) 	continue;
		if (msg.msg_controllen < sizeof(struct cmsghdr))	continue;
	
		iface_index = 0;
		
		for (cmptr = CMSG_FIRSTHDR(&msg); cmptr;cmptr = CMSG_NXTHDR(&msg, cmptr))
		    if (cmptr->cmsg_level == SOL_IP && cmptr->cmsg_type == IP_PKTINFO)
				iface_index = ((struct in_pktinfo *) CMSG_DATA(cmptr))->ipi_ifindex;
	
		if (!(ifr.ifr_ifindex = iface_index))		continue;
		if (ioctl(fd, SIOCGIFNAME, &ifr) == -1)   	continue;
	
		ifr.ifr_addr.sa_family = AF_INET;
		
		if (ioctl(fd, SIOCGIFADDR, &ifr) == -1)   continue;
		    
		iface_addr = ((struct sockaddr_in *) &ifr.ifr_addr)->sin_addr;
	
		/* last ditch loop squashing. */
		if ((packet->hops++) > 20) 			 continue;	
		if (packet->hlen > DHCP_CHADDR_MAX)  continue;

	
		if (packet->op == BOOTREQUEST)	handleBootRequest();
		if (packet->op == BOOTREPLY) 	handleBootReply();
	}
}


/**
 * Handles a bootReply, from the server to the client.
 * 
 * @return returns true on success
 */

bool relay::handleBootReply()	{
	
	/* packet from server send back to client */
	saddr.sin_port 		= htons(DHCP_CLIENT_PORT);
	msg.msg_control 	= NULL;
	msg.msg_controllen 	= 0;
	msg.msg_namelen 	= sizeof(saddr);
	iov.iov_len 		= sz;
	
	/* look up interface index in cache */
	for (iface = ifaces; iface; iface = iface->next)
		if (iface->addr.s_addr == packet->giaddr.s_addr) break;
	
	if (!iface)	return false;
	
	if (_debug)	{
		cout << "Handling packet from Server to Client\n";
	}	
	
	snooper->removeOption82((struct dhcp_packet_with_opts  *) packet, sz);
	
	if (packet->ciaddr.s_addr)
		saddr.sin_addr = packet->ciaddr;
	else 
		if (ntohs(packet->flags) & 0x8000) {
			/* broadcast to 255.255.255.255 */
			msg.msg_controllen 			= sizeof(control_u);
			msg.msg_control 			= control_u.control;
			cmptr 						= CMSG_FIRSTHDR(&msg);
			saddr.sin_addr.s_addr 		= INADDR_BROADCAST;
			pkt 						= (struct in_pktinfo *) CMSG_DATA(cmptr);
			pkt->ipi_ifindex			= iface->index;
			pkt->ipi_spec_dst.s_addr 	= 0;
			msg.msg_controllen 			= cmptr->cmsg_len = CMSG_LEN(sizeof(struct in_pktinfo));
			cmptr->cmsg_level 			= SOL_IP;
			cmptr->cmsg_type 			= IP_PKTINFO;
		} else {
			/* client not configured and cannot reply to ARP. 
			   Insert arp entry direct. */
			saddr.sin_addr 	= packet->yiaddr;
			ifr.ifr_ifindex = iface->index;

			if (ioctl(fd, SIOCGIFNAME, &ifr) != -1 && packet->hlen <= 14) {
			    struct arpreq req;
			    *((struct sockaddr_in *) &req.arp_pa) = saddr;
			    req.arp_ha.sa_family = packet->htype;
			    memcpy(req.arp_ha.sa_data, packet->chaddr, packet->hlen);			    
			    strncpy(req.arp_dev, ifr.ifr_name, 16);
			    req.arp_flags = ATF_COM;
			    ioctl(fd, SIOCSARP, &req);
			}
		}
	
	if(_debug) {
		cout << "Handling boot reply\n";
	}



	while (sendmsg(fd, &msg, 0) == -1 && errno == EINTR);

 return true;
}

/**
 * Handles a boot request from the client to the server
 * 
 * @return returns true on success 
 */

bool relay::handleBootRequest()	{
	
	if(_debug) {
		cout << "Handling boot request\n";
	}


	/* message from client */
	struct namelist *tmp;
	
	/* packets from networks we are broadcasting _too_
	   are explicitly not allowed to be forwarded _from_ */
	for (tmp = servers; tmp; tmp = tmp->next)
		if (tmp->addr.s_addr == 0 && strncmp(tmp->name, ifr.ifr_name, IF_NAMESIZE) == 0) break;

	if (tmp) return false;
	
	/* check if it came from an allowed interface */
	for (tmp = except; tmp; tmp = tmp->next)
		if (strncmp(tmp->name, ifr.ifr_name, IF_NAMESIZE) == 0)	break;
	
	if (tmp) return false;
	
	if (interfaces) {
		for (tmp = interfaces; tmp; tmp = tmp->next)
		    if (strncmp(tmp->name, ifr.ifr_name, IF_NAMESIZE) == 0)	break;
		if (!tmp) return false;
	}
	
	/* already gatewayed ? */
	if (packet->giaddr.s_addr) {
		/* if so check if by us, to stomp on loops. */
		for (iface = ifaces; iface; iface = iface->next)
			if (iface->addr.s_addr == packet->giaddr.s_addr) break;
		
		if (iface) return false;

		gwaddr.s_addr = packet->giaddr.s_addr;
	}	else {
		/* plug in our address */
		packet->giaddr  = iface_addr;
		gwaddr.s_addr	= 0;
	}
	
	
	// ----------------------------------------
	// Snooping begins here!!!!!
	
		
	if (snooper->handlePacket((struct dhcp_packet_with_opts  *) packet, sz, & gwaddr))	{		
		if(_debug) {
			cout << "Growing size of packet from " << sz << " to " << sz+OPTION82LEN << "\n";
		}
		sz+=OPTION82LEN;
	}	else	{
		if(_debug) {
			cout << "Packet size left unchanged\n";
		}
		
	}
	
	// ----------------------------------------	
	
	/* send to all configured servers. */
	for (tmp = servers; tmp; tmp = tmp->next) {
		/* Do this each time round to pick up address changes. */
		if (tmp->addr.s_addr == 0) {
			strncpy(ifr.ifr_name, tmp->name, IF_NAMESIZE);
		    if (ioctl(fd, SIOCGIFBRDADDR, &ifr) == -1)
			continue;
		    saddr.sin_addr =
			((struct sockaddr_in *) &ifr.ifr_addr)->sin_addr;
		} else
		    saddr.sin_addr = tmp->addr;
		
		saddr.sin_port = htons(DHCP_SERVER_PORT);
		
		if(_debug) {
			cout << "Forwarding Bootrequest\n";
		}
		
		while (sendto(fd, packet, sz, 0, (struct sockaddr *) &saddr,sizeof(saddr)) == -1 && errno == EINTR);
	}
	
	/* build address->interface index table for returning answers */
	for (iface = ifaces; iface; iface = iface->next)
		if (iface->addr.s_addr == iface_addr.s_addr) {
		    iface->index = iface_index;
	    	break;
		}
	
	/* not there, add a new entry */
	if (!iface && (iface = (struct interface*) malloc(sizeof(struct interface)))) 	{
		iface->next 	= ifaces;
		ifaces 			= iface;
		iface->addr 	= iface_addr;
		iface->index	= iface_index;
	}
 return true;	
}





































