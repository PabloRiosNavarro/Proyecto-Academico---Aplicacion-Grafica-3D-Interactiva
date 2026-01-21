#include "cabina.h"

cabina::cabina() {

}

void cabina::draw(float rot_brazo,float ext_brazo, float rot_antebrazo,float rot_taladro,bool flat) {

    glPushMatrix();


    glRotatef(giroCabina, 0, 1, 0);

    // Dibujo del cubo de la cabina
    glPushMatrix();
    glTranslatef(0, 0.75f, 0);
    glScalef(1.2f, 1.0f, 1.2f);
    cabina_giratoria.calculateNormalsTriangles();
    cabina_giratoria.calculateNormalsVertexs();
    cabina_giratoria.draw_fill(flat,1.0f, 1.0f, 0.2f);
    glPopMatrix();

    // Dibujo brazo
    glPushMatrix();
    glTranslatef(0, 1.0f, 0.35f);
    brazo.draw(rot_brazo,ext_brazo,rot_antebrazo,rot_taladro,flat);
    glPopMatrix();

    glPopMatrix();
}

void cabina::change_giroCabina(float giro){
    giroCabina+=giro;
}
