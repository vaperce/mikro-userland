#include <mikro/mikro.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
  u32 *buff = malloc(1024 * 768 * 4);

  u32 i = 0;
  for (u32 y = 0; y < 768; y++)
    for (u32 x = 0; x < 1024; x++)
      buff[i++] = (((x * 0x100) / 1024) << 16) | ((y * 0x100) / 768);

  printf("[PREZ] Trying to send data\n");
  while (mikro_send(buff, 1024 * 768 * 4, 1) < 0)
      ;
  printf("[PREZ] Data sent\n");

  while (1)
    ;
}
