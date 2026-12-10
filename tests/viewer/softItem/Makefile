# gtest unit test for petShop pet class
ROOT!=git rev-parse --show-toplevel
VIEWER_FOLDER=${ROOT}/src/viewer

SRCS= main.cpp model_unittests.cpp \
       softItem.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${VIEWER_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main

.PHONY: all clean

.PATH=${VIEWER_FOLDER}

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

softItem.o: ${VIEWER_FOLDER}/softItem.cpp ${VIEWER_FOLDER}/softItem.h

clean:
	@rm -f utest *.o

