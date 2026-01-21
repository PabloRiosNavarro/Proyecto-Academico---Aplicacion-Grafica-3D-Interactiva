#include "brazo.h"

brazo::brazo() {}

void brazo::draw(float rot_brazo, float ext_antebrazo,float rot_antebrazo,float rot_taladro,bool flat) {

    glPushMatrix();

    // Rotación del brazo principal
    glRotatef(rot_brazo, 1, 0, 0);

    // Dibujo brazo
    glPushMatrix();
    glScalef(0.15f, 1.0f, 0.15f);
    glTranslatef(0, 0.25f, 1.3f);//Coloco el brazo un poco por encima y a la derecha de la cabina
    cilindro.calculateNormalsTriangles();
    cilindro.calculateNormalsVertexs();
    cilindro.draw_fill(flat,0.5f, 0.5f, 0.5f);
    glPopMatrix();

    // Dibujo antebrazo
    glPushMatrix();
    glTranslatef(0, 1.25f, 0.15f); //Coloco el antebrazo en la punta del final del brazo principal
    glRotatef(rot_antebrazo, 1, 0, 0); //Uso la rotacion del antebrazo
    antebrazo.draw(ext_antebrazo,rot_taladro,flat);
    glPopMatrix();

    glPopMatrix();
}

