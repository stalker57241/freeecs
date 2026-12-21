#ifndef FREEECS_ENTITY_STORE_H
#define FREEECS_ENTITY_STORE_H

#include "freeecs/ref.h"
#include <stdbool.h>

#include <stddef.h>

#define STORE_MAX 16

#define NULL_ENTITY ((entity_t) 0)
#define NULL_STORE ((store_t) 0)

void ecsEntityInit ( void );
void ecsEntityShutdown ( void );

struct StoreConfiguration {
    component_t component_count;
    component_t* components;
    entity_t entity_capacity;
};

ref_t storeInit(struct StoreConfiguration);
void storeDestroy(ref_t ref);
ref_t spawnEntity(ref_t store);
ref_t entityAddComponent(ref_t ref, component_t component, const void* payload);
void entityRemoveComponent(ref_t ref, const void* payload);

#endif /* FREEECS_ENTITY_STORE_H */