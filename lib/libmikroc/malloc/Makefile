# Makefile
# NOTE: this makefile is NOT included in the mikro build-system.
# It is just designed for testing malloc with linux

CC=clang
CFLAGS=-Wall -Werror -Wextra -DTHREAD_SAFE -DDEBUG

SRC = malloc.c
OBJS = ${SRC:.c=.o}

all: libmalloc.so

%.so: ${OBJS}
	${CC} ${CFLAGS} -shared -o $@ $<

%.o: %.c
	${CC} ${CFLAGS} -MMD -fPIC -c -o $@ $<

clean:
	rm -f *.d *.o *.so

-include $(DEPS)

# EOF
