/*
 * File: malloc_osx.h
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Zone API on OSX
 *
 */

#ifndef MALLOC_OSX_H_
# define MALLOC_OSX_H_

# include <malloc/malloc.h>

void *malloc_zone_malloc(malloc_zone_t *zone, size_t size);
void malloc_zone_free(malloc_zone_t *zone, void* ptr);
malloc_zone_t* malloc_create_zone(vm_size_t start_size, unsigned flags);
void malloc_destroy_zone(malloc_zone_t *zone);
malloc_zone_t* malloc_default_zone(void);
malloc_zone_t* malloc_zone_from_ptr(const void *ptr);
void* malloc_zone_calloc(malloc_zone_t *zone, size_t num_items, size_t size);
void* malloc_zone_valloc(malloc_zone_t *zone, size_t size);
void* malloc_zone_realloc(malloc_zone_t *zone, void *ptr, size_t size);
void* malloc_zone_memalign(malloc_zone_t *zone, size_t alignment, size_t size);

#endif /* !MALLOC_OSX_H_ */
