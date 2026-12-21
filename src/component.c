#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "freeecs/component.h"

struct ComponentData {
	size_t size;
	void (*create)( void* mem, void* payload);
	void (*destroy)( void* component, void* payload);
};

static struct ComponentList {
	unsigned long count;
	struct ComponentData components[COMPONENT_REGISTRY_CAPACITY];
} state = { 0 };


static void componentsUnset ( void ) {
	memset(state.components, 0, sizeof(state.components));
	state.count = 0;
}

void ecsComponentInit ( void ) {
	componentsUnset();
}

void ecsComponentShutdown ( void ) {
	componentsUnset();
}

component_t componentRegister(const struct ComponentMeta* meta) {
	if (!meta || meta->size == 0 || state.count >= COMPONENT_REGISTRY_CAPACITY) return 0;
	struct ComponentData* node = state.components + (state.count++);
	node->size = meta->size;
	node->create = meta->create;
	node->destroy = meta->destroy;
	return node - state.components + 1;
}

size_t componentGetSize(component_t component) {
	if ( component == 0 || component > state.count ) return 0;
	return state.components[component - 1].size;
}

int componentCreate(component_t component, void* mem, const void* payload) {
	if (component == 0 || component > state.count || !mem) return -1;
	struct ComponentData* node = state.components + component - 1;
	if (node->create) node->create(mem, (void*) payload);
	return 0;
}


int componentDestroy(component_t component, void* mem, const void* payload) {
	if (component == 0 || component > state.count || !mem) return -1;
	struct ComponentData* node = state.components + component - 1;
	if (node->destroy) node->destroy(mem, (void*) payload);
	return 0;
}
