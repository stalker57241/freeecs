#ifndef FREEECS_H
#define FREEECS_H

#ifdef __cplusplus
#define CPP extern "C" {
#define ENDCPP }
#else
#define CPP
#define ENDCPP
#endif

CPP

void ecsInit( void );
void ecsShutdown ( void );

ENDCPP

#endif /* FREEECS_H */