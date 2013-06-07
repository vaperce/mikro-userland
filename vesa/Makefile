# Makefile

include ../Makefile.rules

SRC = vesa.c

TARGET = $(BUILD_PATH)vesa
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.d))

include ../Makefile.common
-include $(DEPS)

# EOF
