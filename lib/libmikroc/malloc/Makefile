# Makefile
# NOTE: this makefile is NOT included in the mikro build-system.
# It is just designed for testing malloc under linux or BSD
#

-include Makefile.rules

CC=clang
LOADLIBES=-lpthread
OBJS = ${SRC:.c=.o}
DEPS = ${SRC:.c=.d}

all: ${OUT}

${OUT}: ${OBJS}
	${CC} ${CFLAGDYN} -o $@ $^ ${LOADLIBES}

clean:
	${RM} ${DEPS} ${OBJS} ${OUT}

distclean: clean
	${RM} Makefile.rules env.sh

-include $(DEPS)

Makefile.rules:
	./configure

# EOF
