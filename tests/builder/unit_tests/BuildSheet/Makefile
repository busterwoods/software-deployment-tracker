# Builds and runs the buildSheet unit tests

CXX			= c++
SRC			= ../../../../src
CXXFLAGS	= -Wall -std=c++23 -I/usr/local/include -I$(SRC)/builder -I$(SRC)/viewer
LDFLAGS		= -L/usr/local/lib
LIBS		= -lgtest -lgtest_main
OBJS		= main.o buildSheet_unittests.o buildSheet.o softItem.o

utest: $(OBJS)
	$(CXX) $(CXXFLAGS) -o utest $(OBJS) $(LDFLAGS) $(LIBS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

buildSheet_unittests.o: buildSheet_unittests.cpp $(SRC)/builder/buildSheet.h
	$(CXX) $(CXXFLAGS) -c buildSheet_unittests.cpp

buildSheet.o: $(SRC)/builder/buildSheet.cpp $(SRC)/builder/buildSheet.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/builder/buildSheet.cpp

softItem.o: $(SRC)/viewer/softItem.cpp $(SRC)/viewer/softItem.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/viewer/softItem.cpp

test: utest
	./utest

clean:
	rm -f utest $(OBJS)
