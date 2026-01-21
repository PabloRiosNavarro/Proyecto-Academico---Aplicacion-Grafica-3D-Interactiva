#ifndef TALADRADORA_H
#define TALADRADORA_H
#include "plataforma.h"
#include "cabina.h"

class taladradora
{
public:
    taladradora();
    void draw(bool flat);
    void change_rot_cabina(float new_rot);
    void change_rot_brazo(float new_rot);
    void change_ext_antebrazo(float ext);
    void change_rot_antebrazo(float new_rot);
    void change_rot_taladro(float new_roat);
    void animar();

    enum EstadoAnimacion { BRAZO, ANTEBRAZO, EXTENSION, TALADRAR, CABINA };
    EstadoAnimacion estado = BRAZO;
    bool taladrando=false;
    bool terminado_taladro=false;
    float suma_giro_cabina=0.0f;
    float rot_cabina=0.0f;
    float rot_brazo=0.0f;
    float ext_antebrazo=0.0f;
    float rot_antebrazo=0.0f;
    float rot_taladro=0.0f;
private:
    plataforma plataforma;
    cabina cabina;

};

#endif
