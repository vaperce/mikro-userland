/*
 * File: printf.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: minimal printf implementation
 *
 */

#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "buffer_internal.h"
#include "itoa_base.h"

#ifdef DEBUG
# include <mikro/mikro.h>
#endif

#define BUFF_SIZE 1024
#define ITOA_BUFF_SIZE 128

static void handle_int(s_buff *buff, char mode, int n)
{
  char s[ITOA_BUFF_SIZE];
  unsigned int u = n;

  if (mode == 'd')
    itoa_base(n, s, 10);

  if (mode == 'u')
    uitoa_base(u, s, 10);

  if (mode == 'x')
    itoa_base(n, s, 16);

  if (mode == 'o')
    itoa_base(n, s, 8);

  add_string(buff, s, strlen(s));
}

static void handle_string(s_buff *buff, va_list* args, char mode)
{
  char *p = NULL;
  char c = 0;

  if (mode == 's')
  {
    p = va_arg(*args, char*);
    if (p == NULL)
      add_string(buff, "(null)", 6);
    else
      add_string(buff, p, strlen(p));
    return;
  }
  if (mode == 'c')
  {
    /* Must be int here */
    c = va_arg(*args, int);
    add_char(buff, c);
    return;
  }
}

static void replace_args(s_buff *buff, va_list* args, char mode)
{
  int          ints = 0;

  if (mode == '%')
  {
    add_char(buff, '%');
    return;
  }
  if (mode == 's' || mode == 'c')
  {
    handle_string(buff, args, mode);
    return;
  }
  if (mode == 'd' || mode == 'o' || mode == 'x' || mode == 'u')
  {
    ints = va_arg(*args, int);
    handle_int(buff, mode, ints);
    return;
  }
  else
  {
    add_char(buff, '%');
    add_char(buff, mode);
  }
}

static char *parse_string(const char *format, va_list* args, int *bytes)
{
  int          i = 0;
  s_buff       *buff;

  buff = make_buff(BUFF_SIZE);
  if (!buff)
    abort_print("Printf: cannot alloc a new buffer");

  for (i = 0; format[i]; i++)
  {
    if (format[i] == '%')
      replace_args(buff, args, format[++i]);
    else
      add_char(buff, format[i]);
  }

  *bytes = get_size(buff) + 1;

  return (free_buff_kp(buff));
}

int printf(const char *format, ...)
{
  int     i = 0;
  char    *res = NULL;
  va_list args;

  va_start(args, format);

  res = parse_string(format, &args, &i);
#ifdef DEBUG
  mikro_debug(res);
#endif
  free(res);

  va_end(args);

  return (i);
}
