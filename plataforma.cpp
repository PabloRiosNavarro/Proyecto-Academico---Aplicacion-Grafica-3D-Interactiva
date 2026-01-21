#include "plataforma.h"
#include "cylinder.h"
#include "cube.h"

plataforma::plataforma()
    : cubo(1.0f),
      rueda(0.5f) {


}
void plataforma::draw(bool flat){
    glPushMatrix();
    //Soporte

    glPushMatrix();
        glTranslatef(0.0f, 0.25f, 0.0f); // altura centrada
        glScalef(2.5f, 0.3f, 1.5f);
        cubo.calculateNormalsTriangles();
        cubo.calculateNormalsVertexs();
        cubo.draw_fill(flat,1.0f, 0.5f, 0.0f);
    glPopMatrix();


    //  RUEDAS
    float posX[4] = {-1.1, -1.1, 1.1, 1.1};
    float posZ[4] = {-0.65, 0.65, -0.65, 0.65};

    for(int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(posX[i], 0.1, posZ[i]); // altura centrada en la rueda
        glRotatef(90, 0, 0, 1); // cilindro horizontal
        glScalef(0.3, 0.2, 0.3); // radio, grosor, radio
        rueda.calculateNormalsTriangles();
        rueda.calculateNormalsVertexs();
        rueda.draw_fill(flat,0.0f, 0.0f, 0.0f);
        glPopMatrix();
    }

    glPopMatrix();
}

