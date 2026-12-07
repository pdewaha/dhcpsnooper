#ifndef NETWORKIP_H_
#define NETWORKIP_H_

/**
 * Represents an IP Address, this class is used everywhere
 * an IP Address is stored or handled. 
 */
class networkip
{
private:

/// Stores the IP in String format, e.g.: 192.168.0.1
	char * stringip;
	
/// Stores the IP in binary format, in big endian style
	unsigned char * bin;
	
public:
	networkip();
	networkip(char * pIP);
	networkip(struct in_addr * pIP);
	networkip(networkip * pIP);
	virtual ~networkip();

	char *getStringIP();
	bool setStringIP(char * pIP);
	bool is(char * pIP);
	bool is(networkip * pIP);
	char * toString();	
	unsigned char * toBin();	
};

#endif /*NETWORKIP_H_*/
