#include "ctype.h"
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

#include "tools.h"

extern bool _debug;

using namespace std;


/**
 * Simply lower cases a given string
 * 
 * @param pString a string
 * @return returns the given string in lower case
 */

char * strtolower(char * pString)	{
	for(int i=0;i<strlen(pString);i++)	 pString[i]=(char)tolower(pString[i]);	
 return pString;
}
/**
 * Simply upper cases a given string
 * 
 * @param pString a string
 * @return returns the given string in upper case 
 */

char * strtoupper(char * pString)	{
	for(int i=0;i<strlen(pString);i++)	 pString[i]=(char)toupper(pString[i]);	
 return pString;
}


/**
 * Strips unneeded white spaces from a given string. Keeps whitespaces which
 * are kept in double quotes. This is mainly used for the parser which whitestrips
 * the configuration data befor calculating tokens
 * 
 * @param pString a character string
 * @param pNewlinestoo true if newlines should be stripped too
 * @return returns the stripped character string
 */

char * stripWhitespaces (char * pString, bool pNewlinestoo)	
{	
 	int i,j; 		 	
 	bool inquotes = false;

 	for(i=0,j=0;i<strlen(pString);i++)	{
		
 		if (pString[i]=='"') {
 			inquotes = !inquotes;
 			continue;
 		}

 		if (!inquotes)
 			if (((pString[i]==' '))	|| 	(pString[i]=='\t')	) continue;

 		if ((pNewlinestoo) && pString[i]=='\n') continue;
 
		if (pString[i]=='#')	{
		 	do { 
		 		i++; 
			}	while ((pString[i]!='\n') && (i<strlen(pString)));
			continue;
		}
 		pString[j++]=pString[i];
	}
	 	 	
	pString[j]='\0';
	
	for(i=0,j=0;i<strlen(pString);i++)	{
		if ((pString[i]=='\r')) continue;		
		if ((i==0)  && (pString[0]=='\n')) { continue;}
		if ((pString[i]=='\n') && (i>0) && (pString[i-1]=='\n')) continue;
		pString[j++]=pString[i];
	}
	pString[j]='\0';

 return pString;
}

