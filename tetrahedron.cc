#include "tetrahedron.h"

_tetrahedron::_tetrahedron(float Size)
{
  Vertices.resize(4);

  Vertices[0]=_vertex3f(-Size/2,-Size/2,-Size/2);
  Vertices[1]=_vertex3f(0,-Size/2,Size/2);
  Vertices[2]=_vertex3f(Size/2,-Size/2,-Size/2);
  Vertices[3]=_vertex3f(0,Size/2,0);

  Triangles.resize(4);

  Triangles[0]=_vertex3ui(0,3,1);
  Triangles[1]=_vertex3ui(1,3,2);
  Triangles[2]=_vertex3ui(2,3,0);
  Triangles[3]=_vertex3ui(0,1,2);
}

