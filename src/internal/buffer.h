#ifndef FREEECS_INTERNAL_BUFFER_H
#define FREEECS_INTERNAL_BUFFER_H

#include <stddef.h>

typedef void* Buffer;

#ifdef __cplusplus
extern "C" {
#endif

Buffer spawnBuffer(size_t length, size_t element_size);
void dropBuffer(Buffer buffer);
void bufferClear(Buffer buffer, size_t elemsize, size_t length, unsigned char def);

void bufferSetValue(Buffer buffer, size_t elemsize, size_t offset, const void* value);
int bufferGetValue(Buffer buffer, size_t elemsize, size_t offset, void* pvalue);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_CORE_BUFFER_H */
