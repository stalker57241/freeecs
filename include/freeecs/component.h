#ifndef FREEECS_COMPONENT_H
#define FREEECS_COMPONENT_H

#include <stddef.h>
#include "freeecs/common.h"
#include "freeecs/ref.h"

#define COMPONENT_REGISTRY_CAPACITY 64

#define NULL_COMPONENT ((component_t) 0)

struct ComponentMeta {
	size_t size;
	void (*create)( void* mem, void* payload);
	void (*destroy)( void* component, void* payload);
};

CPP

void ecsComponentInit( void );
void ecsComponentShutdown( void );

component_t componentRegister(const struct ComponentMeta* meta);
size_t componentGetSize(component_t component);
int componentCreate(component_t component, void* mem, const void* payload);
int componentDestroy(component_t component, void* mem, const void* payload);

ENDCPP

#endif /* FREEECS_COMPONENT_H */