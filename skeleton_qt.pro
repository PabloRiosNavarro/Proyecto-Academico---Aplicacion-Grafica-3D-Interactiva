DEFINES += QT_DISABLE_DEPRECATED_UP_TO=0x050F00

HEADERS += \
    antebrazo.h \
    brazo.h \
    cabina.h \
    chess_board.h \
  colors.h \
  basic_object3d.h \
    cone.h \
    cube.h \
    cylinder.h \
  object3d.h \
  axis.h \
    plataforma.h \
    ply_object.h \
    ply_revolution.h \
    poligono_regular.h \
    revolution.h \
    sphere.h \
    taladradora.h \
    taladro.h \
  tetrahedron.h \
#  cube.h \
  glwidget.h \
  window.h \
  file_ply_stl.h \
  vertex.h

SOURCES += \
    antebrazo.cpp \
  basic_object3d.cc \
    brazo.cpp \
    cabina.cpp \
    chess_board.cpp \
    cone.cpp \
    cube.cpp \
    cylinder.cpp \
  object3d.cc \
  axis.cc \
    plataforma.cpp \
    ply_object.cpp \
    ply_revolution.cpp \
    poligono_regular.cpp \
    revolution.cpp \
    sphere.cpp \
    taladradora.cpp \
    taladro.cpp \
  tetrahedron.cc \
#  cube.cc \
  main.cc \
  glwidget.cc \
  window.cc \
  file_ply_stl.cc


LIBS += -lopengl32



CONFIG += c++14
QT += widgets opengl openglwidgets
