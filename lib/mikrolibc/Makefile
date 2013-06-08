# Makefile

include ../../Makefile.rules

SRC = string/strlen.c\
			string/memcpy.c\
			string/strcmp.c\
			string/strncmp.c\
			string/memset.c

CFLAGS += -Iinclude/
CFLAGS += -I../mikrolib/include/
TARGET_LIB = $(BUILD_PATH)mikrolibc
LIB_TYPE = STATIC
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.d))

include ../../Makefile.common
-include $(DEPS)

# EOF
