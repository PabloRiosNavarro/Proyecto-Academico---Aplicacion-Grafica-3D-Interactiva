#ifndef OBJECT3D_H
#define OBJECT3D_H

#include "basic_object3d.h"

class _object3D:public _basic_object3D
{
  public:
  vector<_vertex3ui> Triangles;
  vector<_vertex3f> Normals_Triangles;
  vector<_vertex3f> Normals_Vertexs;
   vector<_vertex2f> TexCoords;
  bool flat_mode=false;
  bool gouraud_mode=false;
  GLuint texture_id = 0;
  int selected_triangle = -1;

  void draw_line();
  void draw_fill(bool flat, float r, float g, float b);
  void draw_chess() ;
  void calculateNormalsTriangles();
  void calculateNormalsVertexs();
  void calculateNormalsSphere();
  void draw_texture(bool lighting, bool flat);
  void draw_selection(int offset = 0);


};

#endif
