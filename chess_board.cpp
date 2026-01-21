#include "chess_board.h"

chess_board::chess_board(float size) {

    Vertices.resize(4);
    Vertices[0] = _vertex3f(-size/2, -size/2, 0);
    Vertices[1] = _vertex3f( size/2, -size/2, 0);
    Vertices[2] = _vertex3f(-size/2,  size/2, 0);
    Vertices[3] = _vertex3f( size/2,  size/2, 0);

    Triangles.resize(2);
    Triangles[0] = _vertex3ui(0, 1, 2);
    Triangles[1] = _vertex3ui(1, 3, 2);

    //  Coordenadas de textura
    TexCoords.resize(4);
    TexCoords[0] = _vertex2f(0.0f, 0.0f); // Mapea a P0
    TexCoords[1] = _vertex2f(1.0f, 0.0f); // Mapea a P1
    TexCoords[2] = _vertex2f(0.0f, 1.0f); // Mapea a P2
    TexCoords[3] = _vertex2f(1.0f, 1.0f); // Mapea a P3

    //  Calcular normales para que la luz funcione
    calculateNormalsTriangles();
    calculateNormalsVertexs();
}

