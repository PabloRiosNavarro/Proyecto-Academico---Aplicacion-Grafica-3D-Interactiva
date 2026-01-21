#include "object3d.h"

using namespace _colors_ne;



void _object3D::draw_line()
{
    glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
    glBegin(GL_TRIANGLES);
    for(unsigned int i=0;i<Triangles.size();i++){
        glVertex3f(Vertices[Triangles[i]._0].x,Vertices[Triangles[i]._0].y,Vertices[Triangles[i]._0].z);
        glVertex3f(Vertices[Triangles[i]._1].x,Vertices[Triangles[i]._1].y,Vertices[Triangles[i]._1].z);
        glVertex3f(Vertices[Triangles[i]._2].x,Vertices[Triangles[i]._2].y,Vertices[Triangles[i]._2].z);
    }

    glEnd();
}


void _object3D::draw_fill(bool flat_mode, float r, float g, float b)
{
    glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
    glBegin(GL_TRIANGLES);
    for(unsigned int i = 0; i < Triangles.size(); i++){
        if (i == selected_triangle) {
            // Lo pongo en amarillo
            glColor3f(1.0f, 1.0f, 0.0f);
        } else {

            glColor3f(r,g,b);

        }
        if(flat_mode)
        {
            // Normal de la CARA
            glNormal3f(
                Normals_Triangles[i].x,
                Normals_Triangles[i].y,
                Normals_Triangles[i].z
                );
        }

        // Vertice 0
        if(!flat_mode){
            glNormal3f(
                Normals_Vertexs[Triangles[i]._0].x,
                Normals_Vertexs[Triangles[i]._0].y,
                Normals_Vertexs[Triangles[i]._0].z
                );
        }
        glVertex3f(
            Vertices[Triangles[i]._0].x,
            Vertices[Triangles[i]._0].y,
            Vertices[Triangles[i]._0].z
            );

        // Vertice 1
        if(!flat_mode){
            glNormal3f(
                Normals_Vertexs[Triangles[i]._1].x,
                Normals_Vertexs[Triangles[i]._1].y,
                Normals_Vertexs[Triangles[i]._1].z
                );
        }
        glVertex3f(
            Vertices[Triangles[i]._1].x,
            Vertices[Triangles[i]._1].y,
            Vertices[Triangles[i]._1].z
            );

        // Vertice 2
        if(!flat_mode){
            glNormal3f(
                Normals_Vertexs[Triangles[i]._2].x,
                Normals_Vertexs[Triangles[i]._2].y,
                Normals_Vertexs[Triangles[i]._2].z
                );
        }
        glVertex3f(
            Vertices[Triangles[i]._2].x,
            Vertices[Triangles[i]._2].y,
            Vertices[Triangles[i]._2].z
            );
    }

    glEnd();
}

void _object3D::draw_chess()
{
    glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
    glBegin(GL_TRIANGLES);
    for(unsigned int i=0;i<Triangles.size();i++){
        if(i%2==0){
            glColor3fv((GLfloat *) &RED);

        }
        else{
            glColor3fv((GLfloat *) &GREEN);
        }
        glVertex3f(Vertices[Triangles[i]._0].x,Vertices[Triangles[i]._0].y,Vertices[Triangles[i]._0].z);
        glVertex3f(Vertices[Triangles[i]._1].x,Vertices[Triangles[i]._1].y,Vertices[Triangles[i]._1].z);
        glVertex3f(Vertices[Triangles[i]._2].x,Vertices[Triangles[i]._2].y,Vertices[Triangles[i]._2].z);
    }

    glEnd();
}

void _object3D::calculateNormalsTriangles(){

    Normals_Triangles.resize(Triangles.size());
    for(unsigned int i=0;i<Triangles.size();i++){
        // Indices de los vertices
        _vertex3ui t = Triangles[i];

        if(t._0 >= Vertices.size() || t._1 >= Vertices.size() || t._2 >= Vertices.size()){
            std::cerr << "Error: indice de triangulo fuera de rango" << i << std::endl;
            Normals_Triangles[i] = _vertex3f(0,0,0);
            continue; // saltar este triangulo en lugar de crashear
        }
        _vertex3f v0 = Vertices[t._0];
        _vertex3f v1 = Vertices[t._1];
        _vertex3f v2 = Vertices[t._2];

        // Vectores del triangulo
        _vertex3f A, B, N;
        A.x = v1.x - v0.x;
        A.y = v1.y - v0.y;
        A.z = v1.z - v0.z;

        B.x = v2.x - v0.x;
        B.y = v2.y - v0.y;
        B.z = v2.z - v0.z;

        // Producto cruz A x B
        N.x = A.y * B.z - A.z * B.y;
        N.y = A.z * B.x - A.x * B.z;
        N.z = A.x * B.y - A.y * B.x;

        // Normalizar para que tenga longitud 1
        float l = sqrt(N.x*N.x + N.y*N.y + N.z*N.z);
        if (l > 0.000001f){  // Comprobamos que la longitud no sea casi 0 ya que normalizar un vector muy pequeño produciria division por cero

            N.x /= l; N.y /= l; N.z /= l;
        }

        Normals_Triangles[i] = N;
    }


}

void _object3D::calculateNormalsVertexs(){
    Normals_Vertexs.resize(Vertices.size());

    // Inicializar a 0
    for (unsigned int i = 0; i < Normals_Vertexs.size(); i++){
        Normals_Vertexs[i] = _vertex3f(0,0,0);
    }

    // Acumular normales de las caras a cada vértice
    for (unsigned int i = 0; i < Triangles.size(); i++){

        _vertex3f n = Normals_Triangles[i];   // normal de la i cara
        _vertex3ui t = Triangles[i];          // indices de los 3 vértices

        if(t._0 >= Vertices.size() || t._1 >= Vertices.size() || t._2 >= Vertices.size()){
            std::cerr << "Error: indice de triangulo fuera de rango " << i << std::endl;
            continue; // saltar este triangulo en lugar de crashear
        }

        // Sumar la normal a cada vertice de la cara
        Normals_Vertexs[t._0].x += n.x;
        Normals_Vertexs[t._0].y += n.y;
        Normals_Vertexs[t._0].z += n.z;

        Normals_Vertexs[t._1].x += n.x;
        Normals_Vertexs[t._1].y += n.y;
        Normals_Vertexs[t._1].z += n.z;

        Normals_Vertexs[t._2].x += n.x;
        Normals_Vertexs[t._2].y += n.y;
        Normals_Vertexs[t._2].z += n.z;
    }

    // Normalizar cada normal de vertice
    for (unsigned int i = 0; i < Normals_Vertexs.size(); i++){
        _vertex3f &n = Normals_Vertexs[i];
        float l = sqrt(n.x * n.x + n.y * n.y + n.z * n.z);

        // Evitamos dividir entre 0 o numeros muy pequeños
        if (l > 0.000001f){
            n.x /= l;
            n.y /= l;
            n.z /= l;
        }
    }
}

//La normal de un punto de una esfera centralizada en el punto de origen es el vector desde el 0 hasta ese puntos (V =P - 0 por lo que V= P)
//por lo que en este caso la propia direccion del vertice es su Normal
void _object3D::calculateNormalsSphere() {
    Normals_Vertexs.resize(Vertices.size());
    for (unsigned int i = 0; i < Vertices.size(); i++) {
        _vertex3f v = Vertices[i];
        float l = sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
        if (l > 0.000001f) {
            // Invertimos las normales multiplicando por -1, debido a q estaban invertidas no se porque
            Normals_Vertexs[i] = _vertex3f(-v.x/l, -v.y/l, -v.z/l);
        }
    }
}

void _object3D::draw_texture(bool lighting, bool flat) {
    //Si no hay textura, salimos
    if (texture_id == 0) return;

    //Activamos textura
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture_id);

    //Pongo color blanco
    glColor3f(1.0f, 1.0f, 1.0f);

    if (lighting) {
        glEnable(GL_LIGHTING);
        //Para q no pinte de azul
        glDisable(GL_COLOR_MATERIAL);

        if (flat) glShadeModel(GL_FLAT);
        else      glShadeModel(GL_SMOOTH);

    } else {
        glDisable(GL_LIGHTING);
    }

    //Dibujamos los triangulos
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBegin(GL_TRIANGLES);

    for (unsigned int i = 0; i < Triangles.size(); i++) {

        if(flat && lighting) {
            glNormal3f(Normals_Triangles[i].x, Normals_Triangles[i].y, Normals_Triangles[i].z);
        }

        for(int v = 0; v < 3; v++) {
            int idx;

            if (v == 0) {
                idx = Triangles[i]._0;
            }
            else if (v == 1) {
                idx = Triangles[i]._1;
            }
            else {
                idx = Triangles[i]._2;
            }


            if(!flat && lighting) {
                glNormal3f(Normals_Vertexs[idx].x, Normals_Vertexs[idx].y, Normals_Vertexs[idx].z);
            }

            // Coordenada de textura
            if (idx < TexCoords.size())
                glTexCoord2f(TexCoords[idx].x, TexCoords[idx].y);

            glVertex3f(Vertices[idx].x, Vertices[idx].y, Vertices[idx].z);
        }
    }

    glEnd();


    glDisable(GL_TEXTURE_2D);

    if (lighting) {
        glEnable(GL_COLOR_MATERIAL);
        glShadeModel(GL_SMOOTH); // Restaurar por defecto
    }
}

void _object3D::draw_selection(int offset)
{
    glDisable(GL_LIGHTING);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glBegin(GL_TRIANGLES);
    for (unsigned int i = 0; i < Triangles.size(); i++) {

        //convertimos el numero de identificacion (ID) de cada triángulo en un color RGB unico
        //el offset es solo para la matriz de hormigas
        int id = i + offset;
        int r = (id >> 16) & 255;
        int g = (id >> 8)  & 255;
        int b = id         & 255;


        glColor3ub(r, g, b);

        // Dibujamos los vertices del triagulo
        glVertex3f(Vertices[Triangles[i]._0].x, Vertices[Triangles[i]._0].y, Vertices[Triangles[i]._0].z);
        glVertex3f(Vertices[Triangles[i]._1].x, Vertices[Triangles[i]._1].y, Vertices[Triangles[i]._1].z);
        glVertex3f(Vertices[Triangles[i]._2].x, Vertices[Triangles[i]._2].y, Vertices[Triangles[i]._2].z);
    }
    glEnd();

    glEnable(GL_LIGHTING);
}
