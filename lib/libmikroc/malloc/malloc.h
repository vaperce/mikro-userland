/*
 * File: malloc.h
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Simple and portable malloc implementation
 *
 */

#ifndef MALLOC_H_
# define MALLOC_H_

# include <stddef.h>

void* malloc(size_t size);
void free(void*);
void* realloc(void* ptr, size_t size);
void* reallocf(void* ptr, size_t size);
void* calloc(size_t nmenb, size_t size);
int posix_memalign(void** ptr, size_t alignment, size_t size);
void* memalign(size_t alignment, size_t size);
void* aligned_alloc(size_t alignment, size_t size);
void* valloc(size_t size);
void* pvalloc(size_t size);

#endif /* !MALLOC_H_ */
