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
#include <ctype.h>
#include <iostream>
using namespace std;

#include "linkedlist.h"

/**
 * Constructor 
 */

linkedlist::linkedlist()
{
     p=NULL;
}
 

/**
 * Appends an object to the linked list
 * 
 * @param pComp Networkcomponent to add to the linked list 
 */

void linkedlist::append(networkcomponent * pComp)
{
     node *q,*t;
 
   if( p == NULL )
   {
        p = new node;
      p->data = pComp;
      p->link = NULL;
   }
   else
   {
        q = p;
      while( q->link != NULL ) q = q->link;
 
      t = new node;
      t->data = pComp;
      t->link = NULL;
      q->link = t;
   }
}

/**
 * Checks if the linked list contains a given element
 * 
 * @param pComp Checks whether this pComp is in the list or not 
 * @return returns true if pComp has been found in the list.
 */

bool linkedlist::hasEntry(networkcomponent * pComp )	{
 	node *q = p;	

	while( q!=NULL )	{
        if( q->data == pComp )	return true;
		q=q->link;
   }

 return false;
}
 
 /**
 * Gets the object at the give position in the linked list
 * 
 * @param i Specifies which object in the sequence should be return
 * @return Returns the Saved networkcomponent at position i
 */
 
networkcomponent * linkedlist::getNum(int i)	{
	int j;
 	node *q = p;
 	
	for (j=0;j<i;j++)	{
		q=q->link;
		if (q==NULL) return NULL;
	}

 return q->data;
}


 /**
 * Count of elements in the linked list
 * 
 * @return Returns the amount of stored objects 
 */
 
 
int linkedlist::count()
{
   node *q;
   int c=0;
   for( q=p ; q != NULL ; q = q->link )c++;
 
   return c;
}

/**
 * Destructor 
 */
 
linkedlist::~linkedlist()
{
     node *q;
   if( p == NULL )
        return;
 
   while( p != NULL )
   {
        q = p->link;

      delete p->data;
      delete p;
      
      p = q;
   }
}

