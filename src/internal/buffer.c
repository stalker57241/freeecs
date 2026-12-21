#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "buffer.h"


#define INDEX(buffer) ((char*) buffer)

Buffer spawnBuffer(size_t length, size_t element_size) {
	if (length == 0 || element_size == 0) return NULL;
	Buffer buffer = malloc(length * element_size);
	if (!buffer) return NULL;
	bufferClear(buffer, element_size, length, 0);

	return buffer;
}
void dropBuffer(Buffer buffer) {
	if (!buffer) return;
	free(buffer);
}

void bufferClear(Buffer buffer, size_t elemsize, size_t length, unsigned char def) {
	if (!buffer) return;
	memset(buffer, def, length * elemsize);
}

void bufferSetValue(Buffer buffer, size_t elemsize, size_t offset, const void* value) {
	if (!buffer || !value) return;
	memcpy(INDEX(buffer) + offset * elemsize, value, elemsize);
}
int bufferGetValue(Buffer buffer, size_t elemsize, size_t offset, void* pvalue) {
	if (!buffer || !pvalue) return -1;
	memcpy(pvalue, INDEX(buffer) + offset * elemsize, elemsize);
	return 0;
}
