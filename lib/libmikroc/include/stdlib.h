/*
 * File: stdlib.h
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Minimal stdlib.h
 *
 */

#ifndef STDLIB_H_
# define STDLIB_H_

void* malloc(size_t size);
void free(void* ptr);
void* realloc(void* ptr, size_t size);
void* calloc(size_t nmenb, size_t size);

#endif /* !STDLIB_H_ */
