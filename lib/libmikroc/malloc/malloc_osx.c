/*
 * File: malloc_osx.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Zone API on OSX
 *
 */

#include "malloc.h"
#include "malloc_debug.h"
#include "malloc_osx.h"

malloc_zone_t default_zone =
{
  .reserved1 = 0,
  .reserved2 = 0,
  .size = 0,
  .malloc = 0,
  .calloc = 0,
  .valloc = 0,
  .free = 0,
  .realloc = 0,
  .destroy = 0,
  .zone_name = 0,
  .batch_malloc = 0,
  .batch_free = 0,
  .introspect = 0,
  .version = 0,
  .memalign = 0,
  .free_definite_size = 0,
  .pressure_relief = 0,
};

void *malloc_zone_malloc(malloc_zone_t *zone, size_t size)
{
  if (zone != &default_zone)
    malloc_abort("Unknown zone, abort...\n");
  return malloc(size);
}

void malloc_zone_free(malloc_zone_t *zone, void* ptr)
{
  if (zone != &default_zone)
    malloc_abort("Unknown zone, abort...\n");
  free(ptr);
}

malloc_zone_t* malloc_create_zone(vm_size_t start_size, unsigned flags)
{
  (void)start_size;
  (void)flags;
  return &default_zone;
}

void malloc_destroy_zone(malloc_zone_t *zone)
{
  if (zone != &default_zone)
    malloc_abort("Unknown zone, abort...\n");
}

malloc_zone_t* malloc_default_zone(void)
{
  return &default_zone;
}

malloc_zone_t* malloc_zone_from_ptr(const void *ptr)
{
  (void)ptr;
  return &default_zone;
}

void* malloc_zone_calloc(malloc_zone_t *zone, size_t num_items, size_t size)
{
  if (zone != &default_zone)
    malloc_abort("Unknown zone, abort...\n");
  return calloc(num_items, size);
}

void* malloc_zone_valloc(malloc_zone_t *zone, size_t size)
{
  if (zone != &default_zone)
    malloc_abort("Unknown zone, abort...\n");
  return valloc(size);
}

void* malloc_zone_realloc(malloc_zone_t *zone, void *ptr, size_t size)
{
  if (zone != &default_zone)
    malloc_abort("Unknown zone, abort...\n");
  return realloc(ptr, size);
}

void* malloc_zone_memalign(malloc_zone_t *zone, size_t alignment, size_t size)
{
  if (zone != &default_zone)
    malloc_abort("Unknown zone, abort...\n");
  return memalign(alignment, size);
}
