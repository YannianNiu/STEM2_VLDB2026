CFLAGS= -std=c++17 -O3 # -g -fno-inline -fno-omit-frame-pointer
SSEFLAGS = -msse2 -mssse3 -msse4.1 -msse4.2 -mavx -mavx2 -march=native
CXX ?= g++
CC ?= gcc
OBJS = common.o farmhash.o helpers.o input_types.o hashutil.o

all: $(OBJS) objmove

common.o: common.cpp common.h
	$(CXX) $(CFLAGS) -Ofast -c common.cpp

farmhash.o: farmhash.cpp farmhash.h
	$(CXX) $(CFLAGS) -Ofast -c farmhash.cpp $(SSEFLAGS)

helpers.o: helpers.cpp helpers.h
	$(CXX) $(CFLAGS) -Ofast -c helpers.cpp

input_types.o: input_types.cpp input_types.h
	$(CXX) $(CFLAGS) -Ofast -c input_types.cpp

hashutil.o: hashutil.cpp hashutil.h
	$(CXX) $(CFLAGS) -c hashutil.cpp

objmove:
	mkdir -p ../build
	mv $(OBJS) ../build	

clean:
	rm -rf $(OBJS)