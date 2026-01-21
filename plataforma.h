#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include "cylinder.h"
#include "cube.h"

class plataforma
{
public:
    plataforma();
    void draw(bool flat);
private:
    _cube cubo;
    _cylinder rueda;
};


#endif
