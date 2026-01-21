#include "revolution.h"

void revolution::draw_revolution(int n) {

    const float PI = 3.14159265358979f;

    vector<_vertex3f> perfil =Vertices; //guardo el perfil inicial y calculo todos los nuevos vertices y triangulos
    int num_points=perfil.size();
    float angulo= 2.0f * PI / n; //Trabajamos en radianes
    Vertices.clear();
    Triangles.clear();


    //Generamos vertices de cada angulo
    for(int i=0;i < n; i++) {
        float ang_actual = i * angulo; //Guardo el angulo actual para cada iteracion
        //Para cada angulo creamos cada punto del perfil con el siguiente bucle
        for(int j=0;j<num_points;j++){
            _vertex3f vertice;
            vertice.x=perfil[j].x * cos(ang_actual);
            vertice.y=perfil[j].y;
            vertice.z=-perfil[j].x * sin(ang_actual);
            Vertices.push_back(vertice);
        }
    }

    //Generamos los triangulos
    for(int i=0;i < n; i++){
        int next = (i + 1) % n; // siguiente perfil (el %n es para cerrar la revolucion entre primer y ultimo perfil)
        for (int j = 0; j < num_points - 1; j++) {
            int p0 = i * num_points + j;
            int p1 = p0 + 1;
            int p2 = next * num_points + j;
            int p3 = p2 + 1;

            //SE PUEDE HACER SUMANDOLE 4 tambien (visto en clase)
            _vertex3ui t1, t2;
            // Triangulo par
            t1._0 = p0; t1._1 = p1; t1._2 = p2;
            // Triangulo impar
            t2._0 = p1; t2._1 = p3; t2._2 = p2;
            Triangles.push_back(t1);
            Triangles.push_back(t2);
        }
    }

}
