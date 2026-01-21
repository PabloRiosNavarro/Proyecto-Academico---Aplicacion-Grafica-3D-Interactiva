#ifndef ANTEBRAZO_H
#define ANTEBRAZO_H
#include "cylinder.h"
#include "taladro.h"
class antebrazo
{
public:
    antebrazo();
    float extension=0.0f;
    void draw(float ext_brazo,float rot_taladro,bool flat);
private:
    _cylinder cilindro = _cylinder(1.0f);
    taladro taladro;

};


#endif
