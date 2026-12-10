# gtest unit tests for the itemCRUD class
ROOT!=git rev-parse --show-toplevel
VIEWER_FOLDER=${ROOT}/src/viewer
ADMIN_FOLDER=${ROOT}/src/admin

SRCS= main.cpp model_unittests.cpp \
       softItem.cpp itemCRUD.cpp category.cpp catCRUD.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${VIEWER_FOLDER} -I${ADMIN_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main -lmariadb

.PHONY: all clean

.PATH=${VIEWER_FOLDER}

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

softItem.o: ${VIEWER_FOLDER}/softItem.cpp ${VIEWER_FOLDER}/softItem.h
itemCRUD.o: ${VIEWER_FOLDER}/itemCRUD.cpp ${VIEWER_FOLDER}/itemCRUD.h ${VIEWER_FOLDER}/softItem.h
category.o: ${ADMIN_FOLDER}/category.cpp
catCRUD.o: ${ADMIN_FOLDER}/catCRUD.cpp

clean:
	@rm -f utest *.o
