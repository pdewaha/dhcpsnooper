#ifndef MAC_H_
#define MAC_H_

/**
 * Represents a MAC address, delivers some basic
 * methods to convert a MAC address from string to
 * bin etc. This Class is used everywhere a MAC is
 * used in the application.
 */
class MAC
{
private:
	/// Stores the MAC in String format e.g.: 0A:0A:0A:0A:0A:0A
	char * mac;
	
	/// Stores the MAC in OID format e.g.: 10.10.10.10.10.10
	char * oid;
	
	/// Stores the MAC in binary format, using 6 Bytes in Bigendian format.
	unsigned char * bin;	
	
public:
	MAC(char * mac);
	virtual ~MAC();

	bool setStringMAC(char * pMAC);
	
	char * getStringMAC()	{ return mac;				}
	char * toString()		{ return getStringMAC();	}
	unsigned char * toBin()	{ return bin;				}
	char * toOid()			{ return oid; 				}
	
	bool convertToBin();
	bool convertToOID();	
};

#endif /*MAC_H_*/
