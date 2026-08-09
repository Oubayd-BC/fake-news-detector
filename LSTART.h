#ifndef LSTART_H_INCLUDED
#define LSTART_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include "ELTARTICLE.h"
#define LongMax 100
typedef struct {
ELEMENT elements[LongMax];
int lg;
} laStruct,*LISTE;

#endif // LSTINT_H_INCLUDED
