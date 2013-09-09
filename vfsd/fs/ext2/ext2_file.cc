/*
 * File: ext2_file.cc
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: File operation on ext2
 *
 */

#include "ext2.hh"
#include "ext2_file.hh"

Ext2File::Ext2File(Ext2Partition *prt, struct Ext2Inode* ino)
  : File(prt),
    _ino (ino)
{
  (void)_ino;
}
