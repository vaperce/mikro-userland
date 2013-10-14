/*
 * File: malloc_osx.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Zone API on OSX
 *
 */

#include <stddef.h>

void free(void*);
void* malloc(size_t size);
void* realloc(void* ptr, size_t size);
void* calloc(size_t nmenb, size_t size);

typedef void* malloc_zone_t;
typedef size_t vm_size_t;

void* reallocf(void* ptr, size_t size)
{
  (void)ptr;
  (void)size;
  return realloc(ptr, size);
}

void* valloc(size_t size)
{
  return malloc(size);
}

void *malloc_zone_malloc(malloc_zone_t *zone, size_t size)
{
  (void)zone;
  return malloc(size);
}

void malloc_zone_free(malloc_zone_t *zone, void* ptr)
{
  (void)zone;
  free(ptr);
}

malloc_zone_t* malloc_create_zone(vm_size_t start_size, unsigned flags)
{
  (void)start_size;
  (void)flags;
  return (malloc_zone_t*)0x42;
}

void malloc_destroy_zone(malloc_zone_t *zone)
{
  (void)zone;
}

malloc_zone_t* malloc_default_zone(void)
{
  return (malloc_zone_t*)0x42;
}

malloc_zone_t* malloc_zone_from_ptr(const void *ptr)
{
  (void)ptr;
  return (malloc_zone_t*)0x42;
}

void* malloc_zone_calloc(malloc_zone_t *zone, size_t num_items, size_t size)
{
  (void)zone;
  return calloc(num_items, size);
}

void* malloc_zone_valloc(malloc_zone_t *zone, size_t size)
{
  (void)zone;
  return malloc(size);
}

void* malloc_zone_realloc(malloc_zone_t *zone, void *ptr, size_t size)
{
  (void)zone;
  return realloc(ptr, size);
}

void* malloc_zone_memalign(malloc_zone_t *zone, size_t alignment, size_t size)
{
  (void)zone;
  (void)alignment;
  return malloc(size);
}
