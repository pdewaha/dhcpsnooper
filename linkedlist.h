#ifndef LINKEDLIST_H_
#define LINKEDLIST_H_

#include "networkcomponent.h"

/**
 * Classical linked list, needed for dynamic
 * allocation of the potential hosts on a switch port	 
 */
class linkedlist
{
   private:
 
 	/// Linked list node, saves the reference to next element and the data
	 struct node
	 {
	      networkcomponent * data;
	      node *link;
	 } *p;
 
   public:
        linkedlist();
        void append			( networkcomponent * pComp );
        int count();
        ~linkedlist();
        

		bool hasEntry(networkcomponent * pComp);
		networkcomponent * getNum(int i);        

};
 


#endif /*LINKEDLIST_H_*/
