#ifndef PLY_OBJECT_H
#define PLY_OBJECT_H
#include "object3d.h"

class ply_object:public _object3D
{
public:
    ply_object(string File_name);
};

#endif
