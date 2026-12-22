#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdalign.h>

#include "freeecs/ref.h"
#include "freeecs/entitystore.h"
#include "freeecs/component.h"
#include "freeecs/query.h"

#include "internal/buffer.h"

#if defined(_MSC_VER) && !defined(__cplusplus)
typedef union {
    long long ll;
    long double ld;
    void* p;
} max_align_t;
#endif

#define COMPONENT_CAPACITY_STEP 32
#define ENTITY_CAPACITY_STEP 256

#define CLAMP(value, a, b) ((value) > (b) ? (b)\
						 : ((value) < (a) ? (a)\
						 :  (value)))

#define COMPONENT_ALIGNMENT alignof(max_align_t)
#define ALIGN_UP(size, align) (((size) + ((align) - 1)) & ~((size_t)((align) - 1)))

struct Store {
	Buffer			compexistsbuffer;
	component_t 	component_count;
	component_t 	*component_types;
	entity_t 		last_entity;
	size_t 			entity_capacity;
	size_t 			entity_stride;
	size_t*	 		offsets;
	unsigned char	*entities;
};

static struct {
	struct Store stores[STORE_MAX];
	store_t store_count;
} state = { 0, 0 };

void ecsEntityInit ( void ) {
	memset(&state, 0, sizeof(state));
}

void ecsEntityShutdown ( void ) {
	for (store_t i = 1; i <= state.store_count; i++) {
		storeDestroy((ref_t) {i, 0, 0});
	}
	memset(&state, 0, sizeof(state));
}

static void bufferSetIdx(Buffer buffer, size_t idx, int value) {
	size_t globalidx = idx >> 3;
	size_t subidx = idx & 0b111u;
	unsigned char elem = 0;
	bufferGetValue(buffer, 1u, globalidx, &elem);
	if (value) elem |= (1u << subidx);
	else elem &= ~(1u << subidx);
	bufferSetValue(buffer, 1u, globalidx, &elem);
}

static int bufferGetIdx(Buffer buffer, size_t idx) {
	size_t globalidx = idx >> 3u;
	size_t subidx = idx & 0b111u;
	unsigned char elem = 0;
	
	bufferGetValue(buffer, 1u, globalidx, &elem);
	return (elem & (1u << subidx)) != 0;
}

static component_t storeGetComponentIndex(struct Store* store, component_t component) {
	for (component_t i = 0; i < store->component_count; i++) {
		if (store->component_types[i] == component) return i;
	}
	return -1;
}
static inline void* storeGetComponentPtr(struct Store* store, entity_t entity, component_t local_idx) {
	return store->entities + (entity - 1) * store->entity_stride + store->offsets[local_idx];
}
ref_t storeInit(struct StoreConfiguration config) {
	if (state.store_count == STORE_MAX - 1) {
		return NULL_REF;
	}
	const store_t refidx = state.store_count + 1;
	
	struct Store* store = state.stores + refidx;

	store->component_count = config.component_count;
	store->last_entity = 0;
	store->offsets = calloc(config.component_count, sizeof(size_t));
	if (!store->offsets) {
		return NULL_REF;
	}
	size_t entity_size = 0;
	for (size_t i = 0; i < config.component_count; i++) {
		store->offsets[i] = entity_size;
		entity_size += ALIGN_UP(componentGetSize(config.components[i]), COMPONENT_ALIGNMENT);
	}
	store->entity_stride = entity_size;
	store->entity_capacity = config.entity_capacity;
	store->entities = calloc(config.entity_capacity, entity_size);
	if (!store->entities) {
		free(store->offsets);
		store->offsets = NULL;
		return NULL_REF;
	}
	store->component_types = calloc(config.component_count, sizeof(component_t));
	if (!store->component_types) {
		free(store->offsets);
		free(store->entities);
		store->offsets = NULL;
		store->entities = NULL;
		return NULL_REF;
	}
	memcpy(store->component_types, config.components, sizeof(component_t) * config.component_count);
	store->compexistsbuffer = spawnBuffer(((config.entity_capacity * config.component_count) + 7) >> 3, 1);
	if (store->compexistsbuffer == NULL) {
		free(store->offsets);
		free(store->entities);
		free(store->component_types);
		store->offsets = NULL;
		store->entities = NULL;
		store->component_types = NULL;
		return NULL_REF;
	}
	state.store_count = refidx;
	return ( ref_t ) { refidx, 0, 0 };
}

void storeDestroy(ref_t ref) {
	if (ref.store == NULL_STORE || ref.store > state.store_count) return;
	struct Store* store = state.stores + ref.store;
	for (entity_t entity = 1; entity <= store->last_entity; entity++) {
		for (component_t component = 0; component < store->component_count; component++) {
			size_t bitidx = (entity - 1) * store->component_count + component;

			if (bufferGetIdx(store->compexistsbuffer, bitidx)) {
				void* mem = storeGetComponentPtr(store, entity, component);
				componentDestroy(store->component_types[component], mem, NULL);
			}
		}
	}
	dropBuffer(store->compexistsbuffer);
	free(store->component_types);
	free(store->offsets);
	free(store->entities);
	memset(store, 0, sizeof(*store));
}

ref_t spawnEntity(ref_t ref) {
	if (ref.store == NULL_STORE || ref.store > state.store_count) return NULL_REF;

	struct Store* store = state.stores + ref.store;

	if (store->last_entity >= store->entity_capacity) return NULL_REF;
	
	ref.entity = ++store->last_entity;
	ref.component = 0;
	return ref;
}
ref_t entityAddComponent(ref_t ref, component_t component, const void* payload) {
	if (ref.store == NULL_STORE || ref.store > state.store_count || ref.entity == NULL_ENTITY) return NULL_REF;
	struct Store* store = state.stores + ref.store;
	if (ref.entity > store->last_entity) {
		return NULL_REF;
	}

	component_t index = storeGetComponentIndex(store, component);
	if (index == (component_t)-1) {
		return NULL_REF;
	}
	size_t bitidx = (ref.entity - 1) * store->component_count + index;
	if (bufferGetIdx(store->compexistsbuffer, bitidx)) {
		return NULL_REF;
	}

	unsigned char* mem = storeGetComponentPtr(store, ref.entity, index);
	memset(mem, 0, componentGetSize(component));
	componentCreate(component, mem, payload);

	ref.component = component;
	bufferSetIdx(store->compexistsbuffer, bitidx, 1);
	return ref;
}

void entityRemoveComponent(ref_t ref, const void* payload) {
	if (ref.store == NULL_STORE || ref.store > state.store_count || ref.entity == NULL_ENTITY) return;
	struct Store* store = state.stores + ref.store;
	if (ref.entity > store->last_entity) return;

	component_t index = storeGetComponentIndex(store, ref.component);
	if (index == (component_t)-1) return;
	
	unsigned char* mem = storeGetComponentPtr(store, ref.entity, index);
	size_t bitidx = (ref.entity - 1) * store->component_count + index;
	if (!bufferGetIdx(store->compexistsbuffer, bitidx)) return;
	bufferSetIdx(store->compexistsbuffer, bitidx, 0);
	componentDestroy(ref.component, mem, payload);
}
struct Query queryCreate(store_t s, component_t count, const component_t* components) {
	struct Query q = {
		.store = s,
		.current_index = 0,
		.count = CLAMP(count, 1, QUERY_MAX_COMPONENTS),
	};
	memcpy(q.components, components, CLAMP(count, 1, QUERY_MAX_COMPONENTS) * sizeof(component_t));
	return q;
}
bool queryNext(struct Query* q, ref_t* ent, void** components) {
	if (!q || q->store == NULL_STORE || q->store > state.store_count) return false;
	struct Store* store = state.stores + q->store;
	if (!store->entities || q->count == 0) return false;
	component_t local_indices[QUERY_MAX_COMPONENTS];
	for (component_t i = 0; i < q->count; i++) {
		local_indices[i] = storeGetComponentIndex(store, q->components[i]);
		if (local_indices[i] == (component_t)-1) {
			q->current_index = store->last_entity;
			return false;
		}
	}

	while (q->current_index < store->last_entity) {
		entity_t entity = (entity_t)(q->current_index + 1);
		size_t base_bit = (size_t)q->current_index * store->component_count;
		q->current_index++;

		bool match = true;
		for (component_t i = 0; i < q->count; i++) {
			if (!bufferGetIdx(store->compexistsbuffer, base_bit + local_indices[i])) {
				match = false;
				break;
			}
		}

		if (match) {
			if (ent) {
				*ent = (ref_t){ .store = q->store, .entity = entity, .component = NULL_COMPONENT };
			}
			if (components) {
				for (component_t i = 0; i < q->count; i++) {
					components[i] = storeGetComponentPtr(store, entity, local_indices[i]);
				}
			}
			return true;
		}
	}

	return false;
}
void queryResetCursor(struct Query* q) {
	if ( q ) q->current_index = 0;
}
