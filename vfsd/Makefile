# Makefile

include ../Makefile.rules

SRC = $(wildcard *.cc)

TARGET = $(BUILD_PATH)vfsd
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.d))

include ../Makefile.common
-include $(DEPS)

# EOF
