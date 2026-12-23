#ifndef FREEECS_ENTITY_STORE_H
#define FREEECS_ENTITY_STORE_H

#include "freeecs/common.h"
#include "freeecs/ref.h"
#include <stdbool.h>

#include <stddef.h>

#define STORE_MAX 16

#define NULL_ENTITY ((entity_t) 0)
#define NULL_STORE ((store_t) 0)

struct StoreConfiguration {
    component_t component_count;
    component_t* components;
    entity_t entity_capacity;
};

CPP

void ecsEntityInit ( void );
void ecsEntityShutdown ( void );


ref_t storeInit(struct StoreConfiguration);
void storeDestroy(ref_t ref);
ref_t spawnEntity(ref_t store);
ref_t entityAddComponent(ref_t ref, component_t component, const void* payload);
void entityRemoveComponent(ref_t ref, const void* payload);

ENDCPP

#endif /* FREEECS_ENTITY_STORE_H */