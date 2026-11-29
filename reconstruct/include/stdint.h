/* Watcom 10.0a ships no <stdint.h>: the types this reconstruction uses, for its
 * 32-bit flat model. */
#ifndef WORMS_STDINT_H
#define WORMS_STDINT_H
typedef signed char    int8_t;
typedef unsigned char  uint8_t;
typedef short          int16_t;
typedef unsigned short uint16_t;
typedef long           int32_t;
typedef unsigned long  uint32_t;
typedef long           intptr_t;
typedef unsigned long  uintptr_t;
#endif
