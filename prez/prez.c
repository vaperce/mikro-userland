#include <mikro/mikro.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
  char *buff = malloc(1280 * 1024 * 4);
  memset(buff, 0xFF, 1280 * 1024 * 4);

  printf("[PREZ] Trying to send data\n");
  while (mikro_send(buff, 1280 * 1024 * 4, 1) < 0)
      ;
  printf("[PREZ] Data sent\n");

  while (1)
    ;
}
