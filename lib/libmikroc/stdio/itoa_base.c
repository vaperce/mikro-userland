/*
 * File: itoa_base.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: convert a number to a string
 *
 */

void itoa_base(int n, char *s, int base)
{
  int  cpt = 0;
  int  i = 0;
  int  neg = 0;
  char buff[20];
  char ref[] = "0123456789abcdefghijklmnopqrstuvwxyz";

  if (n < 0)
  {
    neg = 1;
    n *= -1;
  }

  while (n > 0)
  {
    buff[cpt] = ref[n % base];
    n /= base;
    cpt++;
  }

  if (neg)
    s[i++] = '-';

  for (cpt--; cpt >= 0; cpt--, i++)
    s[i] = buff[cpt];

  s[i] = '\0';
}
