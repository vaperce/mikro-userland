/*
 * File: Inode.hh
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Inode and inode operations
 *
 */

#ifndef INODE_HH_
# define INODE_HH_

struct Inode
{
};

struct InodeAttr
{
};

struct Page
{
};

struct InodeOperations
{
  struct file_operations* default_file_ops;

  virtual int create(struct Inode*,const char*,int,int,struct Inode**) = 0;
  virtual int lookup(struct Inode*,const char*,int,struct Inode**) = 0;
  virtual int link(struct Inode*,struct Inode*,const char*,int) = 0;
  virtual int unlink(struct Inode*,const char*,int) = 0;
  virtual int symlink(struct Inode*,const char*,int,const char*) = 0;
  virtual int mkdir(struct Inode*,const char*,int,int) = 0;
  virtual int rmdir(struct Inode*,const char*,int) = 0;
  virtual int mknod(struct Inode*,const char*,int,int,int) = 0;
  virtual int rename(struct Inode*,const char*,int,struct Inode*,const char*,int) = 0;
  virtual int readlink(struct Inode*,char*,int) = 0;
  virtual int follow_link(struct Inode*,struct Inode*,int,int,struct Inode**) = 0;
  virtual int readpage(struct Inode*, struct Page*) = 0;
  virtual int writepage(struct Inode*, struct Page*) = 0;
  virtual int bmap(struct Inode*,int) = 0;
  virtual void truncate(struct Inode*) = 0;
  virtual int permission(struct Inode*, int) = 0;
  virtual int smap(struct Inode*,int) = 0;
};

#endif /* !INODE_HH_ */
