#ifndef FREEECS_SYSTEM_H
#define FREEECS_SYSTEM_H

#include "freeecs/common.h"
#include "freeecs/ref.h"

typedef void (*system_fn)(ref_t entity, void** components, void* payload);

struct System {
	component_t* req;
	int stageidx;
	component_t count;
	system_fn fn;
};

CPP

void ecsSystemInit(void);
void ecsSystemShutdown(void);

int systemRegister(struct System update, void* payload);
void systemsUpdate(int stageidx, store_t store);

ENDCPP

#endif /* FREEECS_SYSTEM_H */