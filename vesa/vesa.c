#include "vesa.h"

/******** necessary to compile **********/

typedef struct {
  short ax;
  short di;
  short cx;
  short es;
} v8086_regs;

void v8086_int(unsigned int cmd, v8086_regs *regs)
{
  (void)cmd;
  (void)regs;
}

int printf(const char *str, ...)
{
  (void)str;
  return 0;
}

void *alloc(unsigned int size)
{
  (void)size;
  return NULL;
}

void *v8086_alloc(unsigned int size)
{
  (void)size;
  return NULL;
}

int memcpy(void* des, void *src, unsigned int n)
{
  (void)des;
  (void)src;
  (void)n;
  return 0;
}

int strncmp(void *a, void *b, unsigned int n)
{
  (void)a;
  (void)b;
  (void)n;
  return 0;
}

int strncpy(void *a, void *b, unsigned int n)
{
  (void)a;
  (void)b;
  (void)n;
  return 0;
}


/****************************************/

vbe_mode_info       **vbe_get_modes_info(vbe_controller_info *ctrl)
{
  int             modes_count = 0;
  short           *ctrl_modes;
  vbe_mode_info   **modes;
  vbe_mode_info   *mode_tmp;
  v8086_regs      regs;

  ctrl_modes = V86_REALPOINTER(ctrl->videomodes[0], ctrl->videomodes[1]);

  for (int i = 0; ctrl_modes[i] != 0xFFFF; i++)
    modes_count++;

  if (!modes_count)
    return NULL;

  modes = alloc(sizeof(vbe_mode_info*) * (modes_count + 1));
  modes[modes_count] = NULL;
  mode_tmp = v8086_alloc(sizeof(vbe_mode_info));

  for (int i = 0; i < modes_count; i++)
  {
    regs.ax = VESA_CMD_MODE_INFO;
    regs.cx = ctrl_modes[i];
    regs.es = 0x0000;
    regs.di = (unsigned int)mode_tmp & 0xFFFF;
    v8086_int(0x10, &regs);

    if (regs.ax != VESA_VMD_GOOD)
    {
      printf("VESA: can't get a mode %d\n", i);
      modes[i] = VESA_MODE_INFO_NONE;
      continue;
    }

    if ((mode_tmp->attributes & VESA_ATT_LFB) != VESA_ATT_LFB)
    {
      printf("VESA: mode is don't have LFB\n");
      modes[i] = VESA_MODE_INFO_NONE;
      continue;
    }

    if (mode_tmp->memory_model != VESA_MODE_PACKED_PIX &&
        mode_tmp->memory_model != VESA_MODE_DIRECT_COLOR)
    {
      printf("VESA: bad mode memory model %d\n", mode_tmp->memory_model);
      modes[i] = VESA_MODE_INFO_NONE;
      continue;
    }

    modes[i] = alloc(sizeof(vbe_mode_info));
    memcpy(modes[i], mode_tmp, sizeof(vbe_mode_info));
  }

  return modes;
}

vbe_controller_info *vbe_get_controller_info()
{
  vbe_controller_info *ctrl;
  v8086_regs          regs;

  //ctrl = low_addr
  ctrl = (vbe_controller_info*)v8086_alloc(sizeof(vbe_controller_info));
  strncpy(ctrl->signature, "VBE2", 4);
  regs.ax = VESA_CMD_CTRL_INFO;
  regs.es = 0x0000;
  regs.di = (unsigned int)ctrl & 0x0000FFFF;
  v8086_int(0x10, &regs);

  if (regs.ax != VESA_VMD_GOOD || strncmp(ctrl->signature, "VESA", 4) != 0)
  {
    printf("VESA: vesa is not supported: can't get god VBE\n");
    return NULL;
  }

  switch (ctrl->version) {
    case VESA_VBE_1_2:
    case VESA_VBE_2:
    case VESA_VBE_3:
      break;
    default:
      printf("VESA: unknowned version %d\n", ctrl->version);
      return NULL;
  }

  return ctrl;
}

void _start(void)
{
  vbe_controller_info *ctrl;
  vbe_mode_info       **modes;

  ctrl = vbe_get_controller_info();
  if (ctrl == NULL)
    goto error;

  modes = vbe_get_modes_info(ctrl);
  if (modes == NULL)
    goto error;

  for (int i = 0; modes[i]; i++)
  {
    if (modes[i] == (VESA_MODE_INFO_NONE))
      continue;
    printf("[%d] h:%d w:%d\n", i, modes[i]->res_x, modes[i]->res_y);
  }

  while (1); //Receive?

error:
  printf("A fatal error has been ocurred\n");
  while (1);
  //code not recheable
}
