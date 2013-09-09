/*
 * File: main.cc
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Entry point of the vfsd
 *
 */

#include <stdio.h>

#include <drivers/disk.hh>

int main(void)
{
  Disk* d = new Disk(Drive::Master);
  d->findPartitions();

  printf("%d partitions found", d->_prts_size);

  while (1)
    continue;
}
