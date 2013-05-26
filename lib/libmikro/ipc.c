/**
 * \file ipc.c
 * \author Victor Aperce <viaxxx@lse.epita.fr>
 * \brief Mikro IPC basic functionalities
 */

#include <mikro/mikro.h>
#include <mikro/syscall.h>

void *mikro_receive(void *data, size_t *size, size_t *pid)
{
  int res;
  SYSCALL2(SYS_RECEIVE, res, data, *size);

  if (res <= 0)
    return 0;

  *size = res;
  size_t *pid_res = (size_t *) data;
  *pid = *pid_res;

  return (++pid_res);
}

int mikro_send(void *data, size_t size, size_t pid)
{
  int res;
  SYSCALL3(SYS_SEND, res, pid, data, size);

  return res;
}
