/*
 * File: storage.hh
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Abstract Storage device
 *
 */

#ifndef STORAGE_HH_
# define STORAGE_HH_

# include <mikro/types.h>

class Storage
{
  public:
    virtual void readBlock(u64 lba, u16 count, char* buff) = 0;
};

#endif /* !STORAGE_HH_ */
