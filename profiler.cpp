#include "profiler.h"
#include <stdlib.h>
#include <sys/time.h>
#include <cmath>
#include <signal.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <time.h>
#include <sys/time.h>
#include <iostream>

using namespace std;


extern bool _debug;
extern bool _profile;


/**
 * Constructor 
 */

profiler::profiler()
{
	reset();
}
/**
 * Destructor 
 */

profiler::~profiler()
{
}


/**
 * Evaluates the current clock an calculates the second,microsecond double out of it
 * 
 * @return returns a double with seconds and milliseconds 
 */

double profiler::getClock()	{
	double tmp;
	unsigned int msec;
	
	gettimeofday(&tv, &tz);
	tmp = (double) tv.tv_sec;
	msec = (unsigned int) ceil(((double) tv.tv_usec/1000 ));
	tmp += (double) msec/1000;

 return tmp;
}


/**
 * Resets the internal checkpoint to now.
 * 
 * @return returns true on success 
 */

bool profiler::reset()	{
	if (_debug)	{
		cout << "Resetting internal timer\n";
	}	
	start 		= getClock();
	lastpoint	= start; 
 return true;
}

/**
 * Get the runtime since the last reset, checkpoint.
 * 
 * @return Returns seconds with milliseconds 
 */

double profiler::getTotalRuntime()	{
	lastpoint = getClock();
 return lastpoint-start;
}

/**
 * Get the runtime since the last ask. 
 * 
 * @return Returns seconds with milliseconds
 */
double profiler::getRuntimeFromLastAsk()	{
	double tmp, tmp2;
	tmp			= getClock();
	tmp2		= tmp-lastpoint; 
	lastpoint 	= tmp;
 return tmp2;
}	

     
