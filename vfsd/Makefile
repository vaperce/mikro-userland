# Makefile

include ../Makefile.rules

SUB_FOLDERS = drivers fs/ext2 storage .

SRC = $(foreach dir, $(SUB_FOLDERS), $(wildcard $(dir)/*.cc))

CXXFLAGS += -I.

TARGET = $(BUILD_PATH)vfsd
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.d))

include ../Makefile.common
-include $(DEPS)

# EOF
