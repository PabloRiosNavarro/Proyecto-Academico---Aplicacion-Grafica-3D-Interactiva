#include "cone.h"

_cone::_cone(float Size)
{
    Vertices.resize(3);

    Vertices[0]=_vertex3f(0,0,0);
    Vertices[1]=_vertex3f(Size,0,0);
    Vertices[2]=_vertex3f(0,Size,0);

    Triangles.resize(1);

    Triangles[0]=_vertex3ui(0,1,2);

    revolution rev;
    rev.Vertices=Vertices;
    rev.draw_revolution(360);

    Vertices.resize(rev.Vertices.size());
    Triangles.resize(rev.Triangles.size());
    Vertices=rev.Vertices;
    Triangles=rev.Triangles;

}
