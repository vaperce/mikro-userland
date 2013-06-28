# Makefile

include Makefile.rules

SRC = vesa.c

TARGET = $(BUILD_PATH)vesa
STATIC_LIB_DEPS = libmikroc libmikro
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.d))

include $(MK)Makefile.slib_dep
include $(MK)Makefile.common
-include $(DEPS)

# EOF
