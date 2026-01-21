#include "taladradora.h"
#include "plataforma.h"
taladradora::taladradora() {


}
void taladradora::draw(bool flat){
    glPushMatrix();
        plataforma.draw(flat);
        glPushMatrix();
        glTranslatef(0, 0.15f, 0);
        glRotatef(rot_cabina, 0, 1, 0);
        cabina.draw(rot_brazo,ext_antebrazo,rot_antebrazo,rot_taladro,flat);
        glPopMatrix();
    glPopMatrix();
}
void taladradora::change_rot_cabina(float new_rot){
    rot_cabina+=new_rot;
}
void taladradora::change_rot_brazo(float new_rot){
    rot_brazo += new_rot;

    // limito entre vertical y horizontal
    if(rot_brazo < 0.0f)
        rot_brazo = 0.0f;
    if(rot_brazo > 90.0f)
        rot_brazo = 90.0f;

}
void taladradora::change_ext_antebrazo(float ext){
    ext_antebrazo += ext;
    if(ext_antebrazo < 0.0f) ext_antebrazo = 0.0f;
    if(ext_antebrazo > 1.2f) ext_antebrazo = 1.2f;

}
void taladradora::change_rot_antebrazo(float new_rot){
    rot_antebrazo += new_rot;

    // limito entre vertical y horizontal
    if(rot_antebrazo < 0.0f)
        rot_antebrazo = 0.0f;
    if(rot_antebrazo > 90.0f)
        rot_antebrazo = 90.0f;
}

void taladradora::change_rot_taladro(float new_rot){
    rot_taladro += new_rot;

    // limito entre vertical y horizontal
    if(rot_taladro < -45.0f)
        rot_taladro = -45.0f;
    if(rot_taladro > 45.0f)
        rot_taladro = 45.0f;
}

void taladradora::animar() {
    switch(estado) {
    case BRAZO:
        rot_brazo += 1.0f;
        if(rot_brazo >= 90.0f) {
            rot_brazo = 90.0f; // asegurar límite
            estado = ANTEBRAZO;
        }
        break;

    case ANTEBRAZO:
        rot_antebrazo += 1.0f;
        if(rot_antebrazo >= 45.0f) {
            rot_antebrazo = 45.0f;
            estado = EXTENSION;
        }
        break;

    case EXTENSION:
        ext_antebrazo += 0.01f;
        if(ext_antebrazo >= 1.2f) {
            ext_antebrazo = 1.2f;
            estado = TALADRAR;
            taladrando=false;
            terminado_taladro=false;

        }
        break;

    case TALADRAR:

        if(!taladrando && rot_taladro<=45.0f){
            rot_taladro+=1.0f;
        }
        else if(!terminado_taladro){
            taladrando=true;
            rot_taladro-=1.0f;
            if(rot_taladro<=-45.0f){
                terminado_taladro=true;
            }

        }
        if(terminado_taladro){ //Terminamos de taladrar y ponemos el brazo, antebrazo y todo recto
            if(rot_taladro<0.0f){
                rot_taladro+=1.0f;
            }
            else if(ext_antebrazo>0.0f){
                ext_antebrazo-=0.01f;
            }else if(rot_antebrazo>0.0f){
                rot_antebrazo-=1.0f;
            }else if(rot_brazo>0.0f){
                rot_brazo-=1.0f;
            }
            else{
                estado = CABINA;

            }
        }
        break;

    case CABINA:
        suma_giro_cabina+=1.0f;
        cabina.change_giroCabina(1.0f);
        if(suma_giro_cabina>=90.0f){
            suma_giro_cabina=0.0f;
            estado=BRAZO;
        }
        break;
    }
}
