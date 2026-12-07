CFLAGS=-DVERBOSE -DFFLINETREE -O2 -fomit-frame-pointer -L/usr/lib
COMPILER=g++
INCLUDE=/usr/local/lib

OBJS = linkedlist.o profiler.o snoop82.o relay.o main.o port.o tools.o confparser.o host.o nettree.o networkip.o resolver.o dhcpd.o MAC.o networkcomponent.o networkswitch.o snmpc.o dhcpsnooper.o 
	

dhcpsnooper	: $(OBJS)
		@echo "-------- Linking dhcpsnooper ------------------------"
		$(COMPILER) $? -o $@ 
		
.cpp.o	: 
		@echo "-------- Compiling $<"
		$(COMPILER) $(CFLAGS) -I $(INCLUDE)  -c $<

clean	:
		@echo "Cleaning up"
		@rm -f *.o
		@rm -f *.bak
		@rm -f *~


touch	:
		@echo "Touching source files"
		@touch *.cpp 
		@touch *.h

about	: 
		@echo "DhcpSnooper by Patric de Waha 2006"