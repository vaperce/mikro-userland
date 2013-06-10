# Makefile

include ../Makefile.rules

SRC = main.cc

TARGET = $(BUILD_PATH)loopd
STATIC_LIB_DEPS = libmikroc++ libmikroc libmikro
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.d))

include ../Makefile.slib_dep
						  
include ../Makefile.common
-include $(DEPS)

# EOF
