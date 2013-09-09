# Makefile

include Makefile.rules

SRC = new.cc __cxa_pure_virtual.cc

CXXFLAGS += -I../libmikroc/include/
TARGET_LIB = $(BUILD_ROOT_PATH)$(LIB_FOLDER)libmikroc++
LIB_TYPE = STATIC
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.cc=.d))

include $(MK)Makefile.common
-include $(DEPS)

# EOF
