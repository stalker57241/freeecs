#ifndef FREEECS_QUERY_H
#define FREEECS_QUERY_H

#include "freeecs/common.h"
#include "freeecs/entitystore.h"
#include <stdbool.h>

#define QUERY_MAX_COMPONENTS 16

#define QUERY(store, ...) \
	queryCreate((store),\
		sizeof((component_t[]){__VA_ARGS__}) / sizeof(component_t),\
		(component_t[]){__VA_ARGS__})

struct Query {
	store_t store;
	entity_t current_index;
	component_t count;
	component_t components[QUERY_MAX_COMPONENTS];
};

CPP

struct Query queryCreate(store_t, component_t count, const component_t* components);
bool queryNext(struct Query* q, ref_t* ent, void** components);
void queryResetCursor(struct Query*);

ENDCPP

#endif /* FREEECS_QUERY_H */