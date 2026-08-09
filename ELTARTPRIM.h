#ifndef ELTPRIM_H
#define ELTPRIM_H
#include "ELTARTICLE.h"
ELEMENT elementCreer();
void elementDetruire(ELEMENT e);
void elementAffecter(ELEMENT *e1, ELEMENT e2);
void elementCopier(ELEMENT *e1, ELEMENT e2);
void elementLire(ELEMENT *elt);
void elementAfficher(ELEMENT elt);
int  elementComparer(ELEMENT e1, ELEMENT e2);

#endif
