/*
 * File: malloc.h
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Simple and portable malloc implementation
 *
 */

#ifndef MALLOC_H_
# define MALLOC_H_

void free(void*);
void* malloc(size_t size);
void* realloc(void* ptr, size_t size);
void* calloc(size_t nmenb, size_t size);

#endif /* !MALLOC_H_ */
