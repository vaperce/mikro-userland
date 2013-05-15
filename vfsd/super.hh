/*
 * File: super.hh
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Super Block operations
 *
 */

#ifndef SUPER_HH_
# define SUPER_HH_

# include "inode.hh"

struct SuperBlock
{
};

struct StatFs
{
};

struct SuperOperations
{
  virtual void read_inode(struct Inode*) = 0;
  virtual int notify_change(struct Inode*, struct InodeAttr*) = 0;
  virtual void write_inode(struct Inode*) = 0;
  virtual void put_inode(struct Inode*) = 0;
  virtual void put_super(struct SuperBlock*) = 0;
  virtual void write_super(struct SuperBlock*) = 0;
  virtual void statfs(struct SuperBlock*, struct StatFs*, int) = 0;
  virtual int remount_fs(struct SuperBlock*, int*, char*) = 0;
};

#endif /* !SUPER_HH_ */
