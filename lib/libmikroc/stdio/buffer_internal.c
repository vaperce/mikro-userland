/*
 * File: buffer_internal.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: simple buffer implemenation for printf
 *
 */

#include <stdlib.h>
#include "buffer_internal.h"

/* Create a new buffer */
s_buff *make_buff(size_t max)
{
  s_buff *b = NULL;

  b = malloc(sizeof (s_buff));
  if (!b)
    return NULL;

  b->size = 0;
  b->max = max;
  b->tab = malloc(sizeof (char) * max);
  if (!b->tab)
  {
    free(b);
    return NULL;
  }

  return b;
}

/* Reset buffer */
void reset_buff(s_buff *b)
{
  b->size = 0;
}

/* Free buffer */
void free_buff(s_buff *b)
{
  free(b->tab);
  free(b);
}

/* Free buffer but keep string */
char *free_buff_kp(s_buff *b)
{
  char *tmp = b->tab;

  b->tab[b->size] = '\0';
  free(b);

  return (tmp);
}

/* Add a string to buffer and resize it if needed */
void add_string(s_buff *b, const char *str, size_t l)
{
  size_t i = 0;

  if (str == NULL)
    return;

  /* Resize if needed */
  while (b->size + l >= b->max - 1)
  {
    b->max *= 2;
    b->tab = realloc(b->tab, sizeof (char) * b->max);
    if (!b->tab)
      abort_print("Internal buffer: cannot realloc");
  }
  for (i = 0; i < l; i++)
  {
    b->tab[b->size++] = str[i];
  }
  b->tab[b->size] = '\0';
}

/* Same as previous with char */
void add_char(s_buff *b, char c)
{
  /* Resize if needed */
  if (b->size == b->max - 1)
  {
      b->max *= 2;
      b->tab = realloc(b->tab, sizeof(char) * b->max);
      if (!b->tab)
        abort_print("Internal buffer: cannot realloc");
  }
  b->tab[b->size++] = c;
  b->tab[b->size] = '\0';
}

/* Return the pointer to the string buffer */
char *get_string(s_buff *b)
{
  return (b->tab);
}

/* Return the size used in the buffer */
size_t get_size(s_buff *b)
{
  return (b->size-1);
}
