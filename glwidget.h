/*! \file
 * Copyright Domingo Martín Perandres
 * email: dmartin@ugr.es
 * web: http://calipso.ugr.es/dmartin
 * 2003-2019
 * GPL 3
 */


#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <GL/gl.h>
#include <QWindow>
#include <QOpenGLWidget>
#include <QKeyEvent>
#include <QTimer>
#include <QImageReader>
#include <QMessageBox>
#include <QDir>
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>
#include <QOpenGLWidget>
#include <QOpenGLExtraFunctions>
#include <iostream>
#include "vertex.h"
#include "colors.h"
#include "axis.h"
#include "poligono_regular.h"
#include "tetrahedron.h"
#include "cube.h"
#include "cone.h"
#include "cylinder.h"
#include "sphere.h"
#include "ply_object.h"
#include "revolution.h"
#include "chess_board.h"
#include "taladradora.h"

namespace _gl_widget_ne {

  const float X_MIN=-.1;
  const float X_MAX=.1;
  const float Y_MIN=-.1;
  const float Y_MAX=.1;
  const float FRONT_PLANE_PERSPECTIVE=(X_MAX-X_MIN)/2;
  const float BACK_PLANE_PERSPECTIVE=1000;
  const float DEFAULT_DISTANCE=2;
  const float ANGLE_STEP=1;

  typedef enum {MODE_DRAW_POINT,MODE_DRAW_LINE,MODE_DRAW_FILL,MODE_DRAW_CHESS} _mode_draw;
  typedef enum {OBJECT_TETRAHEDRON,OBJECT_CUBE,OBJECT_PLY,OBJECT_CONE,OBJECT_CYLINDER,OBJECT_SPHERE,OBJECT_DRILL, OBJECT_BOARD, OBJECT_MATRIX,OBJECT_POLIGONO} _object;
}

class _window;

class _gl_widget : public QOpenGLWidget, protected QOpenGLExtraFunctions
{
Q_OBJECT
public:
  _gl_widget(_window *Window1);

  void clear_window();
  void change_projection();
  void change_observer();

  void draw_axis();
  void draw_objects();
  void pick(int x, int y);
  QTimer *Timer;

public slots:
  void tick();

protected:
  void resizeGL(int Width1, int Height1) Q_DECL_OVERRIDE;
  void paintGL() Q_DECL_OVERRIDE;
  void initializeGL() Q_DECL_OVERRIDE;
  void keyPressEvent(QKeyEvent *Keyevent) Q_DECL_OVERRIDE;
  void mousePressEvent(QMouseEvent *event) Q_DECL_OVERRIDE;
  void mouseMoveEvent(QMouseEvent *event) Q_DECL_OVERRIDE;
  void wheelEvent(QWheelEvent *event) Q_DECL_OVERRIDE;


private:
  _window *Window;

  _axis Axis;
  _tetrahedron Tetrahedron;
  _cube cube;
  poligono_regular poligono;
  ply_object ply_objeto;
  std::vector<ply_object> ply_matrix;
  _cone cone;
  _sphere sphere;
  _cylinder cylinder;
  taladradora taladradora;
  bool animacionTaladradora; // controla si la animacion esta activa
  QTimer *timer;             // temporizador para animacion
  chess_board board;



  _gl_widget_ne::_object Object;

  bool Draw_point;
  bool Draw_line;
  bool Draw_fill;
  bool Draw_chess;
  bool flat=false;
  bool first_light=false;
  bool second_light=false;
  bool alguna_luz;

  struct Material {
      GLfloat ambient[4];
      GLfloat diffuse[4];
      GLfloat specular[4];
      GLfloat shine;
  };

  Material material_oro;
  Material material_plastico;
  Material material_cobre;
  enum TextureMode {
      TEXTURE_OFF,
      TEXTURE_NO_LIGHT,
      TEXTURE_FLAT,
      TEXTURE_GOURAUD
  };
  TextureMode texture_mode=TEXTURE_OFF;

  int material_activo = 0; // 0=sin material 1=oro, 2=plastico, 3=cobre

  float Observer_angle_x;
  float Observer_angle_y;
  float Observer_distance;
  float light2_move;
  int click_x;
  int click_y;
  bool usar_perspectiva = true;
};

#endif
