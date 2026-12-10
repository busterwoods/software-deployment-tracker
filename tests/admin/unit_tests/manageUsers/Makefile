# Builds and runs the manageUsers unit tests

CXX      = c++
SRC      = ../../../../src
CXXFLAGS = -Wall -std=c++23 -I/usr/local/include -I$(SRC)/admin -I$(SRC)/entry
LDFLAGS  = -L/usr/local/lib
LIBS     = -lgtest -lwttest -lwthttp -lwt -lmariadb
OBJS     = main.o manageUsers_unittests.o manageUsers.o userCRUD.o editableUser.o user.o

.PHONY: all test clean

all: utest

utest: $(OBJS)
	$(CXX) $(CXXFLAGS) -o utest $(OBJS) $(LDFLAGS) $(LIBS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

manageUsers_unittests.o: manageUsers_unittests.cpp $(SRC)/admin/manageUsers.h
	$(CXX) $(CXXFLAGS) -c manageUsers_unittests.cpp

manageUsers.o: $(SRC)/admin/manageUsers.cpp $(SRC)/admin/manageUsers.h $(SRC)/entry/myApp.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/manageUsers.cpp

userCRUD.o: $(SRC)/admin/userCRUD.cpp $(SRC)/admin/userCRUD.h $(SRC)/admin/editableUser.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/userCRUD.cpp

editableUser.o: $(SRC)/admin/editableUser.cpp $(SRC)/admin/editableUser.h $(SRC)/admin/user.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/editableUser.cpp

user.o: $(SRC)/admin/user.cpp $(SRC)/admin/user.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/user.cpp

test: utest
	./utest

clean:
	rm -f utest $(OBJS)
