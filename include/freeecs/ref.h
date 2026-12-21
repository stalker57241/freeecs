#ifndef FREEECS_REF_H
#define FREEECS_REF_H


typedef unsigned long component_t;
typedef unsigned long entity_t;
typedef unsigned long store_t;

typedef struct {
	store_t store;
	entity_t entity;
	component_t component;
} ref_t;

#define NULL_REF (( ref_t ) { 0, 0, 0 })
#define REF_IS_NULL(ref) ( ref.component == 0 && ref.entity == 0 && ref.store == 0)

#endif /* FREEECS_REF_H */
