# Build Witty Pet Shop demo application
# jajerkins, 02/20/2023

# set the executable name and server port
PROG=app
PORT=8080

# set the compiler flags
CXXFLAGS=-Wall

# === do not modify anything below this line ===

.BEGIN:
.if ${.CURDIR} == ${.OBJDIR}
	@echo "Missing the ${.CURDIR}/obj folder for out-of-source builds..."
	@mkdir obj
	@echo "OK, folder created..."
	@echo "Run make Makefile${MFLAGS} again to restart the build\n"
	@echo "make will now exit with an error..."
	@false
.endif

# set the directories containing the source files (outside of .CURDIR)
CXXFLAGS+=-I${.CURDIR}/entry -I${.CURDIR}/login -I${.CURDIR}/admin -I${.CURDIR}/builder -I${.CURDIR}/viewer

# set the directories to search for files not found in .CURDIR
.PATH: ${.CURDIR}/entry ${.CURDIR}/login ${.CURDIR}/admin ${.CURDIR}/builder ${.CURDIR}/viewer

CXXFLAGS+=-std=c++23 -MMD -MP -I/usr/local/include
LDFLAGS=-L/usr/local/lib -lwthttp -lwt -lmariadb

SRCS!=find ${.CURDIR} -type f -name '*.cpp'
OBJS=${SRCS:T:S/cpp$/o/}
DEPS=${SRCS:T:S/cpp$/d/}

.PHONY: all clean start stop

all: ${PROG}

${PROG}: ${OBJS}
	${CXX} ${CXXFLAGS} -o $@ ${OBJS} ${LDFLAGS}

.if !(make(clean) || make(stop))
    -include ${DEPS}
.endif

clean:
	@rm -f ${PROG} ${OBJS} ${DEPS} *.core

start: ${PROG}
	@-ln -sf /usr/local/share/Wt/resources ./resources
	./${PROG} --docroot ../ \
		--http-address 0.0.0.0 --http-port ${PORT} \
		--resource-dir ./resources &

stop:
	@-rm -f ./resources
	@pkill -q ${PROG}
