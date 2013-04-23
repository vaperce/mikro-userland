# Makefile

include ../Makefile.rules

SRC = main.cc

TARGET = $(BUILD_PATH)loopd
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.d))

include ../Makefile.common
-include $(DEPS)

# EOF
