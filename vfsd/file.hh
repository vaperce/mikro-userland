/*
 * File: file.hh
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Abstract File
 *
 */

#ifndef FILE_HH_
# define FILE_HH_

class Partition;

class File
{
  public:
    File(Partition* prt)
      : _prt (prt)
    {
      (void)_prt;
    }

  private:
    Partition* _prt;
};

#endif /* !FILE_HH_ */
