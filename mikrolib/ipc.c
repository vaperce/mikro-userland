/**
 * \file ipc.c
 * \author Victor Aperce <viaxxx@lse.epita.fr>
 * \brief Mikro IPC basic functionalities
 */

#include "mikro.h"
#include "syscall.h"

void *mikro_receive(void *data, size_t *size, size_t *pid)
{
  (void) data;
  (void) size;
  (void) pid;
  return 0;
}

int mikro_send(void *data, size_t size, size_t pid)
{
  (void) data;
  (void) size;
  (void) pid;
  return 0;
}
