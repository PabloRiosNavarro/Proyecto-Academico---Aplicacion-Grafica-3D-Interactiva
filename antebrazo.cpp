#include "antebrazo.h"

antebrazo::antebrazo() {}

void antebrazo::draw(float extension, float rot_taladro,bool flat) {
    glPushMatrix();

    // Dibujamos el cilindro desde su base en el origen
    glPushMatrix();
    glScalef(0.05f, 1.0f + extension, 0.05f);
    cilindro.calculateNormalsTriangles();
    cilindro.calculateNormalsVertexs();
    cilindro.draw_fill(flat,0.6f, 0.6f, 0.6f);
    glPopMatrix();

    //    TALADRO
    glPushMatrix();
    glTranslatef(0, 1.0f + extension, 0); // colocamos el taladro en la punta del cilindro
    glScalef(0.3f, 0.7f, 0.3f);
    glColor3f(0.3f, 0.3f, 0.3f);
    taladro.draw(rot_taladro,flat);
    glPopMatrix();

    glPopMatrix();
}

