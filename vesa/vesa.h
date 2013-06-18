#ifndef VESA_H
# define VESA_H

# include <mikro/mikro.h>
# include <stddef.h>
# include <stdlib.h>
# include <stdio.h>
# include <sys/mman.h>

# define VESA_TAG "[VESA] "
# define VESA_PRINT(format, ...) printf(VESA_TAG format, ##__VA_ARGS__)
# define VESA_EXIT(format, ...)                     \
  {                                                 \
    printf(VESA_TAG "[ERR] " format, ##__VA_ARGS__); \
    vesa_exit();                                    \
  }


# define VESA_MMAP_BASE_ADDR  0x3000
# define VESA_MMAP_SIZE       0x1000

# define VESA_VBE_1_2 0x0102
# define VESA_VBE_2   0x0200
# define VESA_VBE_3   0x0300

# define VESA_CMD_CTRL_INFO 0x4F00
# define VESA_CMD_MODE_INFO 0x4F01

# define VESA_VMD_GOOD 0x004F

# define V86_REALPOINTER(seg, off) ((void*)((seg << 4) + off))

# define VESA_MODE_TEXT         0x00
# define VESA_MODE_CGA_GRAPHICS 0x01
# define VESA_MODE_HERCULE      0x02
# define VESA_MODE_4_PLANE      0x03
# define VESA_MODE_PACKED_PIX   0x04
# define VESA_MODE_256_COLOR    0x05
# define VESA_MODE_DIRECT_COLOR 0x06
# define VESA_MODE_YUH          0x07
# define VESA_MODE_RES_BEG      0x08
# define VESA_MODE_RES_END      0x0F
# define VESA_MODE_OEM_BEG      0x10
# define VESA_MODE_OEM_END      0xFF

# define VESA_MODE_INFO_NONE  ((void*)0xFFFFFFFF)

# define VESA_ATT_LFB 0x90

typedef struct {
  char            signature[4];
  short           version;
  short           oem_string[2];
  unsigned char   capabilities[4];
  short           videomodes[2];
  short           total_memory;
} vbe_controller_info;

typedef struct {
  u16 attributes;
  u8  win_a;
  u8  win_b;
  u16 granularity;
  u16 window_size;
  u16 segment_a;
  u16 segment_b;
  u32 real_func_ptr;
  u16 pitch;

  u16 res_x;
  u16 res_y;

  u8  char_w;
  u8  char_y;
  u8  planes;
  u8  bpp;
  u8  banks;

  u8  memory_model;
  u8  bank_size;
  u8  image_pages;

  u8  reserved0;

  u8  red_mask;
  u8  red_position;

  u8  green_mask;
  u8  green_position;

  u8  blue_mask;
  u8  blue_position;

  u8  rsv_mask;
  u8  rsv_position;

  u8  directcolor_attributes;

  u32 framebuffer;
  u32 offscreen;
  u16 offscreen_size;
  u8  reserved;
} vbe_mode_info;


vbe_controller_info *vbe_get_controller_info(void);
vbe_mode_info       **vbe_get_modes_info(vbe_controller_info *ctrl);


#endif /* !VESA_H */
