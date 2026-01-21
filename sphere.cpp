#include "sphere.h"
#include "revolution.h"

/*****************************************************************************//**
 *
 *  Para hacer la esfera utilizare revolucion para calcular el perfil y ya poder aplicarle la revolucion completa a ese perfil
 *
 *****************************************************************************/

_sphere::_sphere(float Size) {

    Vertices.resize(1);
    Vertices[0]=_vertex3f(0,-Size,0); //El primer vertice sera el punto inferior y los demas puntos lo sacamos con revolucion

    const float PI = 3.14159265358979f;

    vector<_vertex3f> perfil =Vertices;
    int num_points=Vertices.size();
    float angulo= PI / 180; //Trabajamos en radianes
    Vertices.resize(180);

    //Generamos vertices de cada angulo
    for(int i=0;i < 180; i++) {
        float ang_actual = i * angulo; //Guardo el angulo actual para cada iteracion

        //Para cada angulo creamos cada punto del perfil con el siguiente bucle
        for(int j=0;j<num_points;j++){
            _vertex3f vertice_aux;
            vertice_aux.x=Size * sin(ang_actual);
            vertice_aux.y=Size * cos(ang_actual);
            vertice_aux.z=perfil[j].z ;
            Vertices.push_back(vertice_aux);
        }
    }

    revolution rev;
    rev.Vertices=Vertices;
    rev.draw_revolution(360);
    //Le invertimos los triangulos para que en modo flat se calculen correctamente las normales
    //(Ya que respecto a las otras figuras esta tenia los triangulos en otro sentido horario y de esta forma lo arreglamos)
    for (size_t i = 0; i < rev.Triangles.size(); i++) {
        std::swap(rev.Triangles[i]._1, rev.Triangles[i]._2);
    }
    Vertices.resize(rev.Vertices.size());
    Triangles.resize(rev.Triangles.size());
    Vertices=rev.Vertices;
    Triangles=rev.Triangles;
}


