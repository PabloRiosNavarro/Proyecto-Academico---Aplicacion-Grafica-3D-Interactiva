#include "poligono_regular.h"
#include <cmath>

poligono_regular::poligono_regular(int N, int R) {

    // Añadimos el centro en (0,0,0) para poder triangular
    Vertices.push_back(_vertex3f(0.0, 0.0, 0.0));

    for (int i = 0; i < N; i++) {
        // Angulo alpha en radianes
        float alpha = (2.0 * M_PI * i) / N;

        // Calculamos x e y
        // Dejamos z = 0 para que este en el plano XY
        float x = R * cos(alpha);
        float y = R * sin(alpha);
        float z = 0.0;

        Vertices.push_back(_vertex3f(x, y, z));
    }

    // El poligono esta formado por N triangulos que comparten el vertice del origen
    for (int i = 1; i <= N; i++) {
        unsigned int v_actual = i;
        unsigned int v_siguiente = (i % N) + 1; // el % para cerrar el poligono

        Triangles.push_back(_vertex3ui(0, v_actual, v_siguiente));
    }
}

