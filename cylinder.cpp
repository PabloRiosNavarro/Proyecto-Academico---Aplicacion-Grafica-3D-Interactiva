#include "cylinder.h"
#include "revolution.h"

_cylinder::_cylinder(float Size) {


    Vertices.resize(4);
    Vertices[0] = _vertex3f(Size, 0, 0);   // punto inferior
    Vertices[1] = _vertex3f(Size, Size, 0); // punto superior
    Vertices[2] = _vertex3f(0, Size, 0);
    Vertices[3] = _vertex3f(0, 0, 0);

    revolution rev;
    rev.Vertices=Vertices;
    rev.draw_revolution(360);

    Vertices.resize(rev.Vertices.size());
    Triangles.resize(rev.Triangles.size());
    Vertices=rev.Vertices;
    Triangles=rev.Triangles;



}
