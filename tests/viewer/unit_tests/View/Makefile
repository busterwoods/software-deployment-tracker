# Builds and runs the view and viewer unit tests

CXX      = c++
SRC      = ../../../../src
CXXFLAGS = -Wall -std=c++23 -I/usr/local/include -I$(SRC)/viewer -I$(SRC)/admin
LDFLAGS  = -L/usr/local/lib
LIBS     = -lgtest -lwttest -lwthttp -lwt -lmariadb
OBJS     = main.o viewer_unittests.o view.o viewer.o itemCRUD.o softItem.o user.o \
           catCRUD.o category.o

.PHONY: test clean

utest: $(OBJS)
	$(CXX) $(CXXFLAGS) -o utest $(OBJS) $(LDFLAGS) $(LIBS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

viewer_unittests.o: viewer_unittests.cpp $(SRC)/viewer/view.h $(SRC)/viewer/viewer.h
	$(CXX) $(CXXFLAGS) -c viewer_unittests.cpp

view.o: $(SRC)/viewer/view.cpp $(SRC)/viewer/view.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/viewer/view.cpp

viewer.o: $(SRC)/viewer/viewer.cpp $(SRC)/viewer/viewer.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/viewer/viewer.cpp

itemCRUD.o: $(SRC)/viewer/itemCRUD.cpp $(SRC)/viewer/itemCRUD.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/viewer/itemCRUD.cpp

softItem.o: $(SRC)/viewer/softItem.cpp $(SRC)/viewer/softItem.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/viewer/softItem.cpp

user.o: $(SRC)/admin/user.cpp $(SRC)/admin/user.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/user.cpp

catCRUD.o: $(SRC)/admin/catCRUD.cpp $(SRC)/admin/catCRUD.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/catCRUD.cpp

category.o: $(SRC)/admin/category.cpp $(SRC)/admin/category.h
	$(CXX) $(CXXFLAGS) -c $(SRC)/admin/category.cpp

test: utest
	./utest

clean:
	rm -f utest $(OBJS)