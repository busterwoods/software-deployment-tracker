# gtest unit test for petShop pet class
ROOT!=git rev-parse --show-toplevel
ADMIN_FOLDER=${ROOT}/src/admin

SRCS= main.cpp model_unittests.cpp \
       editableUser.cpp user.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${ADMIN_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main

.PHONY: all clean

.PATH=${ADMIN_FOLDER}

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

editableUser.o: ${ADMIN_FOLDER}/editableUser.cpp ${ADMIN_FOLDER}/editableUser.h ${ADMIN_FOLDER}/user.h
user.o: ${ADMIN_FOLDER}/user.h ${ADMIN_FOLDER}/user.cpp

clean:
	@rm -f utest *.o

