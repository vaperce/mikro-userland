# Makefile

include Makefile.rules

SRC = string/strlen.c\
			string/memcpy.c\
			string/strcmp.c\
			string/strncmp.c\
			string/memset.c\
			string/strncpy.c\
			malloc/malloc.c\
			malloc/malloc_debug.c\
			stdlib/abort.c\
			sys/mman.c\
			stdio/buffer_internal.c\
			stdio/itoa_base.c\
			stdio/printf.c\
			_start.c

CFLAGS += -Iinclude/
CFLAGS += -I../libmikro/include/
CFLAGS += -D__MIKRO__
TARGET_LIB = $(BUILD_ROOT_PATH)$(LIB_FOLDER)libmikroc
LIB_TYPE = STATIC
OBJS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.o))
DEPS	= $(addprefix $(BUILD_PATH), $(SRC:.c=.d))

include $(MK)Makefile.common
-include $(DEPS)

# EOF
