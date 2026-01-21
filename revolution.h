#ifndef REVOLUTION_H
#define REVOLUTION_H

#include "object3d.h"

class revolution:public _object3D
{
public:
    vector<_vertex3ui> Triangles;
    revolution() = default;
    void draw_revolution(int n);

};

#endif
