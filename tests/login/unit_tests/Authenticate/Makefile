# gtest unit tests for the authenticate class
ROOT!=git rev-parse --show-toplevel
LOGIN_FOLDER=${ROOT}/src/login
ADMIN_FOLDER=${ROOT}/src/admin

SRCS= main.cpp model_unittests.cpp \
       user.cpp editableUser.cpp userCRUD.cpp authenticate.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${LOGIN_FOLDER} -I${ADMIN_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main -lmariadb

.PHONY: all clean

.PATH: ${LOGIN_FOLDER} ${ADMIN_FOLDER}

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

user.o: ${ADMIN_FOLDER}/user.cpp ${ADMIN_FOLDER}/user.h
authenticate.o: ${LOGIN_FOLDER}/authenticate.cpp ${LOGIN_FOLDER}/authenticate.h ${ADMIN_FOLDER}/user.h

clean:
	@rm -f utest *.o
