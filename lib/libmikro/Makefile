# Makefile

include ../../Makefile.rules

SRC = ipc.c debug.c mman.c vm8086.c

CFLAGS += -Iinclude/
TARGET_LIB = $(BUILD_ROOT_PATH)$(LIB_FOLDER)libmikro
LIB_TYPE = STATIC
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.d))

include ../../Makefile.common
-include $(DEPS)

# EOF
