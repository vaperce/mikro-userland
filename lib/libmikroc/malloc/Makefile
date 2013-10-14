# Makefile
# NOTE: this makefile is NOT included in the mikro build-system.
# It is just designed for testing malloc under linux or BSD
#

-include Makefile.rules

CC=clang
CPPFLAGS=-MMD -DTHREAD_SAFE -DDEBUG
CFLAGS=-Wall -Werror -Wextra -fPIC
LOADLIBES=-lpthread
SRC = malloc.c
OBJS = ${SRC:.c=.o}
DEPS = ${SRC:.c=.d}

all: ${OUT}

${OUT}: ${OBJS}
	${CC} ${CFLAGDYN} -o $@ $< ${LOADLIBES}

clean:
	${RM} ${DEPS} ${OBJS} ${OUT} Makefile.rules

-include $(DEPS)

Makefile.rules:
	./configure

# EOF
