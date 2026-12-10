# Builds and runs the manageCategories unit tests

CXX      = c++
SRC      = ../../../../src
CXXFLAGS = -Wall -std=c++23 -I/usr/local/include -I$(SRC)/admin
LDFLAGS  = -L/usr/local/lib
LIBS     = -lgtest -lwttest -lwthttp -lwt -lmariadb
OBJS     = main.o manageCategories_unittests.o manageCategories.o catCRUD.o category.o user.o

.PHONY: test clean

utest: $(OBJS)
	$(CXX) $(CXXFLAGS) -o utest $(OBJS) $(LDFLAGS) $(LIBS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

manageCategories_unittests.o: manageCategories_unittests.cpp $(SRC)/admin/manageCategories.h
	$(CXX) $(CXXFLAGS) -c manageCategories_unittests.cpp

manageCategories.o: $(SRC)/admin/manageCategories.cpp $(SRC)/admin/manageCategories.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/manageCategories.cpp

catCRUD.o: $(SRC)/admin/catCRUD.cpp $(SRC)/admin/catCRUD.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/catCRUD.cpp

category.o: $(SRC)/admin/category.cpp $(SRC)/admin/category.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/category.cpp

user.o: $(SRC)/admin/user.cpp $(SRC)/admin/user.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/user.cpp

test: utest
	./utest

clean:
	rm -f utest $(OBJS)
