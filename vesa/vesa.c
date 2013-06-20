#include <string.h>
#include "vesa.h"

static char*  mmap_base = NULL;

void vesa_exit(void)
{
  if (mmap_base)
  {
    munmap(mmap_base, VESA_MMAP_SIZE);
  }

  VESA_PRINT("vesa_exit()\n");
  while (1);
}

void *v8086_alloc(unsigned int size)
{
  static char *base = NULL;
  char        *res;

  if (!base)
  {
    base = mmap((void *) VESA_MMAP_BASE_ADDR,
                VESA_MMAP_SIZE,
                PROT_READ | PROT_WRITE,
                MAP_PRIVATE,
                0,
                0);
/* waiting MAP_FAILED definition
**  if (base == MAP_FAILED)
**    VESA_EXIT("mmap failed\n");
*/
    mmap_base = base;

    if (mmap_base != (void*)VESA_MMAP_BASE_ADDR)
      VESA_EXIT("mmap don't return the needed address\n");
  }

  if (mmap_base + VESA_MMAP_SIZE < base + size)
    VESA_EXIT("Limit of v8086 allocation reached");

  res = base;
  base += size;
  return res;
}

vbe_mode_info       **vbe_get_modes_info(vbe_controller_info *ctrl)
{
  int             modes_count = 0;
  unsigned short  *ctrl_modes;
  vbe_mode_info   **modes;
  vbe_mode_info   *mode_tmp;
  struct VM86Regs regs;

  ctrl_modes = V86_REALPOINTER(ctrl->videomodes[1], ctrl->videomodes[0]);

  while (ctrl_modes[modes_count++] != 0xFFFF)
    ;

  if (!modes_count)
    return NULL;

  modes = malloc(sizeof(vbe_mode_info*) * modes_count);
  modes[modes_count] = NULL;
  v8086_alloc(modes_count * 2);
  mode_tmp = v8086_alloc(sizeof(vbe_mode_info));

  for (int i = 0; i < modes_count; i++)
  {
    regs.ax = VESA_CMD_MODE_INFO;
    regs.cx = ctrl_modes[i];
    regs.di = (unsigned int)mode_tmp & 0xFFFF;
    if (mikro_vm8086(&regs, 0x10) < 0)
    {
      VESA_PRINT("syscall vm8086 failed to get mode!");
      modes[i] = VESA_MODE_INFO_NONE;
      continue;
    }

    if (regs.ax != VESA_VMD_GOOD)
    {
      VESA_PRINT("invalid mode %d\n", i);
      modes[i] = VESA_MODE_INFO_NONE;
      continue;
    }

    if ((mode_tmp->attributes & VESA_ATT_LFB) != VESA_ATT_LFB)
    {
      VESA_PRINT("mode %d don't have LFB\n", i);
      modes[i] = VESA_MODE_INFO_NONE;
      continue;
    }

    if ((mode_tmp->memory_model != VESA_MODE_PACKED_PIX) &&
        (mode_tmp->memory_model != VESA_MODE_DIRECT_COLOR))
    {
      VESA_PRINT("mode %d has a bad memory model: %x\n", i,
          mode_tmp->memory_model);
      modes[i] = VESA_MODE_INFO_NONE;
      continue;
    }

    modes[i] = malloc(sizeof(vbe_mode_info));
    memcpy(modes[i], mode_tmp, sizeof(vbe_mode_info));
  }

  return modes;
}

vbe_controller_info *vbe_get_controller_info()
{
  vbe_controller_info *ctrl;
  struct VM86Regs     regs;

  //ctrl = low_addr
  ctrl = (vbe_controller_info*)v8086_alloc(sizeof(vbe_controller_info));
  strncpy(ctrl->signature, "VBE2", 4);
  regs.ax = VESA_CMD_CTRL_INFO;
  regs.di = (unsigned int)ctrl & 0x0000FFFF;
  if (mikro_vm8086(&regs, 0x10) < 0)
    VESA_EXIT("syscall vm8086 for get ctrl failed\n");

  if (regs.ax != VESA_VMD_GOOD || strncmp(ctrl->signature, "VESA", 4) != 0)
    VESA_EXIT("vesa is not supported: can't get good VBE\n");

  switch (ctrl->version) {
    case VESA_VBE_1_2:
    case VESA_VBE_2:
    case VESA_VBE_3:
      break;
    default:
      VESA_PRINT("unknown version %d\n", ctrl->version);
      return NULL;
  }

  return ctrl;
}

static void *enable_mode(u16 mode, void *paddr, size_t size)
{
  struct VM86Regs regs;

  regs.ax = 0x4F02;
  regs.bx = (mode & 0x1FF) | 0x4000;

  if (mikro_vm8086(&regs, 0x10) < 0)
    return NULL;

  if (regs.ax == 1)
    return NULL;

  VESA_PRINT("frame buffer is at 0x%x size: %d\n", (unsigned int) paddr, size);
  return mikro_mmap_phys(NULL, paddr, ((size - 1) / 0x1000) + 1, 0x3);
}

int main(void)
{
  vbe_controller_info *ctrl;
  vbe_mode_info       **modes;
  int                 resMode = -1;
  u32                 *buff;
  void                *buffReal;
  size_t              lolPID, messSize;
  void                *fb;
  char                *fbPtr;
  size_t              buffSize;
  unsigned short      *ctrl_modes;

  VESA_PRINT("Init\n");
  ctrl = vbe_get_controller_info();
  if (ctrl == NULL)
    goto error;

  ctrl_modes = V86_REALPOINTER(ctrl->videomodes[1], ctrl->videomodes[0]);
  modes = vbe_get_modes_info(ctrl);
  if (modes == NULL)
    goto error;

  for (int i = 0; modes[i]; i++)
  {
    if (modes[i] == VESA_MODE_INFO_NONE)
      continue;

    VESA_PRINT("[%x] h:%d w:%d bpp:%d\n", ctrl_modes[i], modes[i]->res_x, modes[i]->res_y,
        modes[i]->bpp);
  }

  for (int i = 0; modes[i]; i++)
  {
    if (modes[i] == VESA_MODE_INFO_NONE)
      continue;

    if (modes[i]->res_x == 1024 && modes[i]->res_y == 768 &&
        modes[i]->bpp == 32)
    {
      resMode = i;
      break;
    }
  }

  if (resMode == -1)
    goto error;

  if (!(fb = enable_mode(ctrl_modes[resMode],
          (void *) modes[resMode]->framebuffer,
          (modes[resMode]->bpp >> 3) * modes[resMode]->res_x *
          modes[resMode]->res_y)))
    goto error;

  VESA_PRINT("mask r:%d b:%d g:%d\n", modes[resMode]->red_mask,
      modes[resMode]->green_mask,
      modes[resMode]->blue_mask);

  VESA_PRINT("pos r:%d b:%d g:%d\n", modes[resMode]->red_position,
      modes[resMode]->green_position,
      modes[resMode]->blue_position);

  buffSize = modes[resMode]->res_x * modes[resMode]->res_y * 4;
  buffReal = malloc(buffSize + 4);
  VESA_PRINT("Receiving data...\n");
  while (1)
  {
    messSize = buffSize + 4;
    buff = mikro_receive(buffReal, &messSize, &lolPID);

    if (messSize != buffSize)
    {
      VESA_PRINT("Bad sent buffer size\n");
      continue;
    }

    fbPtr = fb;

    u32 pix;
    u32 temp_pix;
    u32 *ptr_pix;
    u32 j = 0;

    for (u32 y = 0; y < modes[resMode]->res_y; y++)
    {
      for (u32 x = 0; x < modes[resMode]->res_x; x++)
      {
        pix = 0;

        temp_pix = (buff[j] & 0xFF);
        pix |=
          ((temp_pix * ((1 << (modes[resMode]->red_mask + 1)) - 1)) / 0xFF)
          << modes[resMode]->red_position;

        temp_pix = ((buff[j] >> 8) & 0xFF);
        pix |=
          ((temp_pix * ((1 << (modes[resMode]->green_mask + 1)) - 1)) / 0xFF)
          << modes[resMode]->green_position;

        temp_pix = ((buff[j++] >> 16) & 0xFF);
        pix |=
          ((temp_pix * ((1 << (modes[resMode]->blue_mask + 1)) - 1)) / 0xFF)
          << modes[resMode]->blue_position;

        ptr_pix = (u32 *) fbPtr;
        *ptr_pix = pix;

        fbPtr += (modes[resMode]->bpp >> 3);
      }
    }
  }

error:
  VESA_EXIT("A fatal error has occurred\n");
  //code not reachable
}
