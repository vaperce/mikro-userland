# Makefile
# NOTE: this makefile is NOT included in the mikro build-system.
# It is just designed for testing malloc under linux or BSD

CC=clang
CPPFLAGS=-MMD -DTHREAD_SAFE -DDEBUG
CFLAGS=-Wall -Werror -Wextra -fPIC
LOADLIBES=-lpthread
OUT=libmalloc.so
SRC = malloc.c
OBJS = ${SRC:.c=.o}
DEPS = ${SRC:.c=.d}

all: ${OUT}

%.so: ${OBJS}
	${CC} -shared -o $@ $< ${LOADLIBES}

clean:
	${RM} ${DEPS} ${OBJS} ${OUT}

-include $(DEPS)

# EOF
