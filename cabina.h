#ifndef CABINA_H
#define CABINA_H
#include "cube.h"
#include "brazo.h"
class cabina
{
public:
    cabina();
    float giroCabina=0.0f;
    void draw(float rot_brazo,float ext_brazo,float rot_antebrazo,float rot_taladro, bool flat);
    void change_giroCabina(float giro);
private:
    _cube cabina_giratoria;
    brazo brazo;

};

#endif
