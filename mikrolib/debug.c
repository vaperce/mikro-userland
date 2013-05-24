/**
 * \file debug.c
 * \author Victor Aperce <viaxxx@lse.epita.fr>
 * \brief Debug syscall
 */

#include "mikro.h"
#include "syscall.h"

int mikro_debug(char *str)
{
  int res;
  SYSCALL1(SYS_DEBUG, res, str);

  return res;
}
