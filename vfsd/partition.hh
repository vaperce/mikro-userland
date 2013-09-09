/*
 * File: partition.hh
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Partition
 *
 */

#ifndef PARTITION_HH_
# define PARTITION_HH_

class File;
class Storage;

class Partition
{
  public:
    virtual File* open(const char* name) = 0;
    virtual int read(File* f, char* buff, size_t off, size_t size) = 0;

  protected:
    Storage* _sto;
};

#endif /* !PARTITION_HH_ */
