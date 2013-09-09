/*
 * File: ext2.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Minimalist read only ext2 implementation
 *
 */

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include <storage.hh>

#include "ext2.hh"
#include "ext2_private.hh"
#include "ext2_file.hh"

#define MIN(A,B) ((A) > (B) ? (B) : (A))

Ext2Partition::Ext2Partition()
{
  ext2GetSuper();
  ext2GetBlock();
  _wd = ext2GetInode(EXT2_ROOT_INO);
}

File* Ext2Partition::open(const char* name)
{
  struct Ext2Inode* new_ino;
  Ext2File* new_f;

  if ((new_ino = ext2GetFileFromDir(_wd, name)) == 0)
    return (File*)NULL;

  new_f = new Ext2File(this, new_ino);

  return new_f;
}

int Ext2Partition::read(File* f, char* buff, size_t off, size_t size)
{
  (void)f;
  (void)buff;
  (void)off;
  (void)size;

  return 0;
}

void Ext2Partition::ext2GetSuper()
{
  _spb = new Ext2Super();
  // XXX: Check for errors
  _sto->readBlock(*_lba + EXT2_SPB_OFFSET,
                  EXT2_SPB_SIZE / 512, (char*)_spb);
  // XXX: Check for errors

  if (_spb->s_magic != EXT2_SUPER_MAGIC)
    printf("Invalid super block in ext2 partition");
}

void Ext2Partition::ext2GetBlock()
{
  _bgd = new Ext2BlockGroupEntry();
  // XXX: Check for errors
  _sto->readBlock(*_lba + EXT2_BGD_OFFSET,
                  (1024 << _spb->s_log_block_size) / 512,
                  (char*)_bgd);
  // XXX: Check for errors
}

struct Ext2Inode* Ext2Partition::ext2GetInode(u32 ino_nb)
{
  u32 bg = (ino_nb - 1) / _spb->s_inodes_per_group;
  u32 ino_idx = (ino_nb - 1) % _spb->s_inodes_per_group;
  u32 blk = _bgd[bg].bg_inode_table *
            (1024 << (_spb->s_log_block_size))+
            ino_idx * _spb->s_inode_size;

  char buff[1024 << _spb->s_log_block_size];
  struct Ext2Inode* new_ino = new Ext2Inode();
  // XXX: Check for errors
  _sto->readBlock(*_lba + blk / 512, 1, buff);
  // XXX: Check for errors

  memcpy(new_ino, buff + (blk % 512), sizeof (struct Ext2Inode));

  return new_ino;
}

void Ext2Partition::ext2ReadBlkFromDisk(u32 ext2_blk_idx, u32 ext2_blk_size,
                                        char* buff)
{
  _sto->readBlock(*_lba + ((ext2_blk_size / 512) * ext2_blk_idx),
                  ext2_blk_size / 512, buff);
  // XXX: Check for errors
}

u32 Ext2Partition::findBlockID(const struct Ext2Inode* file, u32 blk_nb,
                               u32 blk_size)
{
  if (blk_nb < EXT2_SIMPLE_INDIR)
    return file->i_block[blk_nb];

  u32 blk_id_per_blk = blk_size / sizeof (u32);
  u32 buff[blk_id_per_blk];
  u32 limit = blk_id_per_blk;
  u32 pow = blk_id_per_blk;
  u16 count = 0;
  u32 current_id = EXT2_SIMPLE_INDIR;

  blk_nb -= EXT2_SIMPLE_INDIR;
  while (blk_nb > limit)
  {
    count++;
    blk_nb -= pow;
    pow *= blk_id_per_blk;
    limit += pow;
  }

  if (current_id + count > EXT2_TRIPLE_INDIR)
    printf("Incorrect block id");

  memcpy(buff, (void*)file->i_block, 15 * sizeof (u32));
  current_id += count;
  ext2ReadBlkFromDisk(buff[current_id], blk_size, (char*)buff);
  // XXX: Check for errors

  while (count)
  {
    pow /= blk_id_per_blk;
    current_id = blk_nb / pow;
    blk_nb = blk_nb % pow;
    ext2ReadBlkFromDisk(buff[current_id], blk_size, (char*)buff);
    --count;
  }

  return buff[blk_nb];
}

struct Ext2Inode* Ext2Partition::ext2GetFileFromDir(const struct Ext2Inode* dir,
                                                    const char* name)
{
  if ((dir->i_mode & EXT2_S_IFDIR) == 0)
    printf("Inode does not point to a directory");

  u32 blk_size = 1024 << _spb->s_log_block_size;
  char blk_buff[blk_size];
  char *current;
  u32 blocks = dir->i_blocks / (blk_size / 512);
  u32 name_len = strlen(name);
  u32 total = dir->i_size;
  u32 current_read = 0;

  for (u32 i = 0; i < blocks; i++)
  {
    u32 blk_current = findBlockID(dir, i, blk_size);
    if (blk_current == 0)
      break;

    ext2ReadBlkFromDisk(blk_current, blk_size, blk_buff);
    current = blk_buff;

    while (1)
    {
      struct Ext2DirectoryEntry* dirent = (struct Ext2DirectoryEntry*)current;

      if (dirent->name_len == name_len)
        if (!strncmp(name, dirent->name, name_len))
          return ext2GetInode(dirent->inode);

      current_read += dirent->rec_len;
      if (current_read >= total)
        return 0;
      if ((((u32)current - (u32)blk_buff) + dirent->rec_len) >= blk_size)
        break;
      current += dirent->rec_len;
    }
  }

  return 0;
}

void Ext2Partition::ext2ReadFileContent(const struct Ext2Inode* file,
                                        char* buff, u32 off, u32 size)
{
  u32 blk_size = 1024 << _spb->s_log_block_size;
  u32 current_block_nb = off / blk_size;

  off %= blk_size;
  while (size)
  {
    u32 blk_current = findBlockID(file, current_block_nb++, blk_size);
    if (blk_current == 0)
      break;

    if (size > blk_size && off == 0)
    {
      ext2ReadBlkFromDisk(blk_current, blk_size, buff);
      size -= blk_size;
      buff += blk_size;
    }
    else
    {
      char tmp_buff[blk_size];
      u32 to_read = MIN(blk_size - off, size);

      ext2ReadBlkFromDisk(blk_current, blk_size, tmp_buff);
      memcpy(buff, tmp_buff + off, to_read);
      size -= to_read;
      buff += to_read;
      off = 0;
    }
  }
}
