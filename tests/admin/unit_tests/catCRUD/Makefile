# gtest unit tests for the catCRUD class
ROOT!=git rev-parse --show-toplevel
ADMIN_FOLDER=${ROOT}/src/admin

SRCS= main.cpp model_unittests.cpp \
       category.cpp catCRUD.cpp
OBJS=${SRCS:S/cpp$/o/g}

CXXFLAGS=-Wall -std=c++23
CXXFLAGS+=-I/usr/local/include -I${ADMIN_FOLDER}
LDFLAGS=-L/usr/local/lib -lgtest -lgtest_main -lmariadb

.PHONY: all clean

.PATH=${ADMIN_FOLDER}

all: utest

utest: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

category.o: ${ADMIN_FOLDER}/category.cpp ${ADMIN_FOLDER}/category.h
catCRUD.o: ${ADMIN_FOLDER}/catCRUD.cpp ${ADMIN_FOLDER}/catCRUD.h ${ADMIN_FOLDER}/category.h

clean:
	@rm -f utest *.o
