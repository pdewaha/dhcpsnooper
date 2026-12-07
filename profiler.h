#ifndef PROFILER_H_
#define PROFILER_H_
   
#include <stdlib.h>
#include <sys/time.h>
    
/**
 * The Profiler is used to profile the time useage
 * of snmp queries on switches. It can be used
 * for any purpose. It measures the time in microseconds.
 */    
class profiler
{
private:
/// Contains the start time 
	 double start;
/// Contains the time of the checkpoint, where we asked for the time	 
	 double lastpoint;

/// Structure containing time information returned from the sytem calls
     struct timeval tv;
     
/// Structure containing timezone information returned from the sytem calls, not needed!     
     struct timezone tz;
	
public:
	bool reset();
	double getClock();
	double getRuntimeFromLastAsk();
	double getTotalRuntime();

	profiler();
	virtual ~profiler();
};

#endif /*PROFILER_H_*/
