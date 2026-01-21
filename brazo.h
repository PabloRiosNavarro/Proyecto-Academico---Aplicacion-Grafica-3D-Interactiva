#ifndef BRAZO_H
#define BRAZO_H
#include "cylinder.h"
#include "antebrazo.h"
class brazo
{
public:
    brazo();
    float anguloBrazo=0.0f;
    void draw(float rot_brazo,float ext_antebrazo,float rot_antebrazo, float rot_taladro,bool flat);
private:
    _cylinder cilindro = _cylinder(1.0f);
    antebrazo antebrazo;
};

#endif
