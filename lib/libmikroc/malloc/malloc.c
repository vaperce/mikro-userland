/*
 * File: malloc.c
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description: Simple and portable malloc implementation
 *
 */

#include <sys/mman.h> // For mmap and munmap
#include <string.h> // For memcpy and memset

#ifdef DEBUG
# ifdef __MIKRO__
#  include <mikro/mikro.h>
# else /* __MIKRO__ */
#  include <unistd.h>
# endif
#endif

#ifdef THREAD_SAFE
# include <pthread.h>
pthread_mutex_t malloc_mutex = PTHREAD_MUTEX_INITIALIZER;
# define MALLOC_LOCK pthread_mutex_lock(&malloc_mutex);
# define MALLOC_UNLOCK pthread_mutex_unlock(&malloc_mutex);
#else
# define MALLOC_LOCK
# define MALLOC_UNLOCK
#endif

#define MIN(A, B) ((A) > (B) ? (B) : (A))

#define PAGE_SHIFT 12
#define PAGE_SIZE (1 << PAGE_SHIFT)
#define MIN_SHIFT 5
#define MIN_SIZE (1 << MIN_SHIFT)

// This struct has to be aligned on a machine word
struct malloc_meta
{
  size_t len;
  struct malloc_meta* next;
  struct malloc_meta* prev;
  size_t free;
  char data[0];
};

typedef struct malloc_meta* pmeta;

pmeta list_heads[PAGE_SHIFT - 1];

#define META_SIZE (sizeof (struct malloc_meta))

void malloc_abort(const char* s)
{
#ifdef DEBUG
# ifdef __MIKRO__
  mikro_debug((char*)s);
# else /* __MIKRO__ */
  write(STDOUT_FILENO, s, strlen(s));
# endif
#else
  (void)s;
#endif
  while (1)
    ;
}

__attribute__((const)) static size_t order(size_t l)
{
  size_t order = 0;
  size_t current = 1;

  if (!l)
    return 0;

  while ((l & current) == 0)
  {
    current <<= 1;
    order++;
  }

  return order;
}

static void add_to_free_list(pmeta new)
{
  pmeta list_head = list_heads[order(new->len) - MIN_SHIFT];
  new->free = 1;

  new->next = list_head;
  new->prev = NULL;
  if (list_head)
    list_head->prev = new;
  list_head = new;
}

static void remove_from_free_list(pmeta to_del)
{
  pmeta list_head = list_heads[order(to_del->len) - MIN_SHIFT];
  to_del->free = 0;

  if (list_head == to_del)
    list_head = to_del->next;
  if (to_del->next)
    to_del->next->prev = to_del->prev;
  if (to_del->prev)
    to_del->prev->next = to_del->next;
}

static size_t round_up_binary(size_t n)
{
  char   res = 0;
  size_t cur = 1;

  while (n > (cur << res))
    res++;

  return (res);
}

static size_t size_to_page_number(size_t size)
{
  return (size / PAGE_SIZE) + 1;
}

static pmeta create_meta(void* p, size_t l)
{
  pmeta meta = (pmeta)p;
  meta->len = l;
  meta->free = 0;
  return meta;
}

static pmeta create_buddy(pmeta b)
{
  size_t buddy = (size_t)b;
  b->len >>= 1;
  buddy += b->len;
  pmeta buddy_meta = (pmeta)buddy;
  buddy_meta->len = b->len;

  return buddy_meta;
}

static pmeta find_buddy(pmeta s)
{
  size_t addr = (size_t)s;
  addr ^= s->len;

  return (pmeta)(addr);
}

static pmeta get_meta(void* ptr)
{
  char* cptr = ptr;
  return (pmeta)(cptr - META_SIZE);
}

static pmeta split(pmeta b, size_t s)
{
  if (b->len == s || b->len == MIN_SIZE)
    return b;

  pmeta buddy = create_buddy(b);
  add_to_free_list(buddy);

  return split(b, s);
}

static pmeta fusion(pmeta b, size_t s)
{
  if (b->len >= PAGE_SIZE || b->len == s)
    return b;

  pmeta buddy = find_buddy(b);
  if (!buddy->free || buddy->len != b->len)
    return b;

  remove_from_free_list(buddy);
  pmeta left_buddy = MIN(b, buddy);
  left_buddy->len <<= 1;
  return fusion(left_buddy, s);
}

static void* large_malloc(size_t size)
{
  void* ptr = mmap(0, size, PROT_READ | PROT_WRITE,
                    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (ptr == MAP_FAILED)
  {
    malloc_abort("[MALLOC] MMAP ERROR\n");
    return NULL;
  }
  pmeta meta = create_meta(ptr, size);

  return meta->data;
}

static pmeta find_free_block(size_t size)
{
  size_t current = order(size) - MIN_SHIFT;
  size_t max = PAGE_SHIFT - 2;

  for (; current < max; current++)
  {
    pmeta block = list_heads[current];
    if (block)
    {
      remove_from_free_list(block);
      return block;
    }
  }

  return NULL;
}

static void* buddy_malloc(size_t size)
{
  pmeta block = find_free_block(size);
  if (block)
  {
    block = split(block, size);
    return block->data;
  }

  void* ptr = mmap(0, size, PROT_READ | PROT_WRITE,
                    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (ptr == MAP_FAILED)
  {
    malloc_abort("[MALLOC] MMAP ERROR\n");
    return NULL;
  }

  pmeta meta = create_meta(ptr, PAGE_SIZE);
  meta = split(meta, size);
  return meta->data;
}

void free(void* ptr)
{
  if (ptr == NULL)
    return;

  MALLOC_LOCK;
  pmeta meta = get_meta(ptr);
  meta = fusion(meta, PAGE_SIZE);
  if (meta->len >= PAGE_SIZE)
  {
    MALLOC_UNLOCK;
    if (munmap(meta, meta->len) != 0)
    {
      malloc_abort("[FREE] MUNMAP ERROR\n");
    }
    return;
  }
  else
  {
    meta->free = 1;
    add_to_free_list(meta);
  }
  MALLOC_UNLOCK;
}

static size_t internal_size(size_t size)
{
  size += META_SIZE;

  if (size > PAGE_SIZE)
    return size_to_page_number(size) * PAGE_SIZE;

  if (size < MIN_SIZE)
    size = MIN_SIZE;
  size = 1 << round_up_binary(size);
  return size;
}

void* malloc(size_t size)
{
  if (!size)
    return NULL;

  void* ptr = NULL;
  size = internal_size(size);

  if (size > PAGE_SIZE)
  {
    ptr = large_malloc(size);
    return ptr;
  }

  MALLOC_LOCK;
  ptr = buddy_malloc(size);
  MALLOC_UNLOCK;
  return ptr;
}

void* realloc(void* ptr, size_t size)
{
  if (!ptr)
    return malloc(size);
  if (!size)
  {
    free(ptr);
    return NULL;
  }

  size_t user_size = size;
  size = internal_size(size);
  pmeta meta = get_meta(ptr);

  if (size <= PAGE_SIZE)
  {
    if (size == meta->len)
    {
      return ptr;
    }
    else if (size > meta->len)
    {
      MALLOC_LOCK;
      size_t previous_size = meta->len - META_SIZE;
      meta = fusion(meta, size);
      if (meta->len == size)
      {
        meta->free = 0;
        MALLOC_UNLOCK;

        if (ptr != meta->data)
          memcpy(meta->data, ptr, previous_size);
        return meta->data;
      }
      MALLOC_UNLOCK;
    }
    else if (size < meta->len)
    {
      MALLOC_LOCK;
      meta = split(meta, size);
      MALLOC_UNLOCK;
      return meta->data;
    }
  }

  size = user_size;
  void* new_ptr = malloc(size);
  if (!new_ptr)
    return NULL;
  pmeta mmeta = get_meta(ptr);
  memcpy(new_ptr, ptr, MIN(size, mmeta->len - META_SIZE));
  free(ptr);

  return new_ptr;
}

void* calloc(size_t nmenb, size_t size)
{
  size_t mem_size = nmenb * size;
  void* ptr = NULL;

  if (!mem_size)
    return NULL;

  ptr = malloc(mem_size);
  memset(ptr, 0, mem_size);
  return ptr;
}
