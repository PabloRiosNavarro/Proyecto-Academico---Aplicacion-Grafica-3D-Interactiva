#include "ply_object.h"
#include <vector>
#include "file_ply_stl.h"
#include <QDir>
#include <iostream>

ply_object::ply_object(string File_name) {
    _file_ply file_ply;
    vector<float> points_coordinate;
    vector<unsigned int> triangles_position;
    cout << "Intentando abrir: " << File_name << endl;
    if(file_ply.open(File_name)==1){
        file_ply.read(points_coordinate,triangles_position);
    }
    else{
        cout << "Error: the file cannot be opened" << endl;
        return;
    }

    Vertices.resize(points_coordinate.size()/3);
    for (unsigned int i=0; i<Vertices.size(); i++) {
        Vertices[i] = _vertex3f(points_coordinate[3*i],
                                points_coordinate[3*i+1],
                                points_coordinate[3*i+2]);
    }

    Triangles.resize(triangles_position.size()/3);
    for (unsigned int i=0; i<Triangles.size(); i++) {
        Triangles[i] = _vertex3ui(triangles_position[3*i],
                                  triangles_position[3*i+2],
                                  triangles_position[3*i+1]);

    }
    cout << "PLY cargado: " << Vertices.size() << " vertices, "
         << Triangles.size() << " triangulos." << endl;

}
