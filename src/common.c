#include "freeecs/entitystore.h"
#include "freeecs/component.h"
#include "freeecs/system.h"
#include "freeecs/common.h"


void ecsInit( void ) {
	ecsComponentInit();
	ecsEntityInit();
	ecsSystemInit();
}
void ecsShutdown ( void ) {
	ecsSystemShutdown();
	ecsEntityShutdown();
	ecsComponentShutdown();
}