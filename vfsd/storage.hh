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

class Partition;

class Storage
{
  public:
    Storage()
      : _prts_size(0),
        _prts(0)
    {
    }
    virtual void readBlock(u64 lba, u16 count, char* buff) = 0;
    virtual int findPartitions() = 0;

    size_t _prts_size;
    Partition** _prts;
};

#endif /* !STORAGE_HH_ */
