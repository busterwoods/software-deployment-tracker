# Builds and runs the buildCRUD unit tests

CXX      = c++
SRC      = ../../../../src
CXXFLAGS = -Wall -std=c++23 -I/usr/local/include -I$(SRC)/builder -I$(SRC)/viewer -I$(SRC)/admin
LDFLAGS  = -L/usr/local/lib
LIBS     = -lgtest -lgtest_main -lmariadb
OBJS     = main.o buildCRUD_unittests.o buildCRUD.o buildSheet.o softItem.o itemCRUD.o category.o catCRUD.o

utest: $(OBJS)
	$(CXX) $(CXXFLAGS) -o utest $(OBJS) $(LDFLAGS) $(LIBS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

buildCRUD_unittests.o: buildCRUD_unittests.cpp $(SRC)/builder/buildCRUD.h
	$(CXX) $(CXXFLAGS) -c buildCRUD_unittests.cpp

buildCRUD.o: $(SRC)/builder/buildCRUD.cpp $(SRC)/builder/buildCRUD.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/builder/buildCRUD.cpp

buildSheet.o: $(SRC)/builder/buildSheet.cpp $(SRC)/builder/buildSheet.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/builder/buildSheet.cpp

softItem.o: $(SRC)/viewer/softItem.cpp $(SRC)/viewer/softItem.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/viewer/softItem.cpp

itemCRUD.o: $(SRC)/viewer/itemCRUD.cpp
	$(CXX) $(CXXFLAGS) -c $(SRC)/viewer/itemCRUD.cpp

category.o: $(SRC)/admin/category.cpp
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/category.cpp

catCRUD.o: $(SRC)/admin/catCRUD.cpp
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/catCRUD.cpp

test: utest
	./utest

clean:
	rm -f utest $(OBJS)
