# Makefile

include ../../Makefile.rules

SRC = ipc.c debug.c

CFLAGS += -Iinclude/
TARGET_LIB = $(BUILD_PATH)mikrolib
LIB_TYPE = STATIC
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.d))

include ../../Makefile.common
-include $(DEPS)

# EOF
