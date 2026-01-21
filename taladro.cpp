#include "taladro.h"

taladro::taladro() {}

void taladro::draw(float angulo,bool flat){
    glPushMatrix();

    glRotatef(angulo,0, 0, 1);

    // dibujar el cono
    cono.calculateNormalsTriangles();
    cono.calculateNormalsVertexs();
    cono.draw_fill(flat,0.8f, 0.8f, 0.8f);
    glPopMatrix();
}
