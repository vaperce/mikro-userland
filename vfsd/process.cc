/*
 * File: process.cc
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Process register in VFS
 *
 */

#include <process.hh>

Process::Process(File* current)
 : _current_d (current)
{
  for (size_t i = 0; i < MAX_FD; i++)
    _fds[i] = (File*)NULL;
}
