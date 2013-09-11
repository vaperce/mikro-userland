# Makefile

include Makefile.rules

SUB_FOLDERS = drivers fs/ext2 storage .

SRC = $(foreach dir, $(SUB_FOLDERS), $(wildcard $(dir)/*.cc))

CXXFLAGS += -I.

TARGET = $(BUILD_PATH)vfsd
STATIC_LIB_DEPS = libmikroc++ libmikroc libmikro
OBJS    = $(addprefix $(BUILD_PATH), $(SRC:.cc=.o))
DEPS    = $(addprefix $(BUILD_PATH), $(SRC:.cc=.d))

include $(MK)Makefile.slib_dep
include $(MK)Makefile.common
-include $(DEPS)

# EOF
