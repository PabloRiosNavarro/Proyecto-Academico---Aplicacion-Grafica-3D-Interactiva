#ifndef TALADRO_H
#define TALADRO_H
#include "cone.h"
class taladro
{
public:
    taladro();
    void draw(float anguloCircular,bool flat);
    _cone cono=_cone(0.5f);
};

#endif
