#include <stdlib.h>

#include "freeecs/system.h"
#include "freeecs/query.h"

typedef unsigned long system_t;

struct SystemNode {
	struct SystemNode* next;
	int stageidx;
	struct Query query;
	component_t count;
	system_fn fn;
	void* payload;
};

static struct SystemList {
	struct SystemNode* head;
	struct SystemNode* tail;
} systems = { 0 };

static void systemsUnset( void ) {
	systems.head = NULL;
	systems.tail = NULL;
}

void ecsSystemInit(void) {
	systemsUnset();
}

void ecsSystemShutdown(void) {
	struct SystemNode* node = systems.head;
	while (node) {
		struct SystemNode* next = node->next;
		free(node);
		node = next;
	}
	systemsUnset();
}

int systemRegister(struct System system, void* payload) {
	if (system.count == 0 || !system.req || !system.fn) return -1;
	struct SystemNode* node = malloc(sizeof(struct SystemNode));
	if (!node) return -1;

	node->query = queryCreate(NULL_STORE, system.count, system.req);
	node->fn = system.fn;
	node->payload = payload;
	node->count = system.count;
	node->stageidx = system.stageidx;
	node->next = NULL;
	
	if (!systems.head) {
		systems.head = node;
		systems.tail = node;
	} else {
		systems.tail->next = node;
		systems.tail = node;
	}
	return 0;
}

static void systemUpdate(struct SystemNode* node, store_t store) {
	node->query.store = store;
	queryResetCursor(&node->query);

	ref_t entity;
	void* components[QUERY_MAX_COMPONENTS] = { NULL };
	while (queryNext(&node->query, &entity, components))
		node->fn(entity, components, node->payload);
}

void systemsUpdate(int stageidx, store_t store) {
	for (struct SystemNode* node = systems.head; node; node = node->next) {
		if (node->stageidx == stageidx)
			systemUpdate(node, store);
	}
}
