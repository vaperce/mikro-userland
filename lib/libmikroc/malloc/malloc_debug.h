/*
 * File: malloc_debug.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Tools to debug malloc
 *
 */

#ifndef MALLOC_DEBUG_H_
# define MALLOC_DEBUG_H_

#ifdef DEBUG

void malloc_print(const char* s);
void malloc_print_nb(size_t n, int base);

# define PRINT_STR(STR) malloc_print(STR)
# define PRINT_DEC(A) malloc_print_nb(A, 10)
# define PRINT_HEX(A) malloc_print_nb(A, 16)
# else
# define PRINT_STR(STR)
# define PRINT_DEC(A)
# define PRINT_HEX(A)
#endif

__attribute__((noreturn)) void malloc_abort(const char* s);

#endif /* !MALLOC_DEBUG_H_ */
