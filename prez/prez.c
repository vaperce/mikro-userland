#include <mikro/mikro.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  void *buff = malloc(1024 * 768 * 4);
  memset(buff, 0xFFFFFF, 1024 * 768 * 4);

  while (mikro_send(buff, 1024 * 768 * 4, 1) < 0)
      ;

  while (1)
    ;
}
