#include "glwidget.h"
#include "window.h"
#include <QOpenGLWidget>
#include <QOpenGLFunctions>

using namespace std;
using namespace _gl_widget_ne;
using namespace _colors_ne;

_gl_widget::_gl_widget(_window *Window1):Window(Window1), ply_objeto("ant.ply"),board(2.0f),poligono(4,5)
{
    setMinimumSize(300, 300);
    setFocusPolicy(Qt::StrongFocus);

    //INICIALIZO TODOS LOS OBJETOS CON SUS NORMALES DE TRIANGULOS Y VERTICES:
    Tetrahedron.calculateNormalsTriangles();
    Tetrahedron.calculateNormalsVertexs();

    cube.calculateNormalsTriangles();
    cube.calculateNormalsVertexs();

    cone.calculateNormalsTriangles();
    cone.calculateNormalsVertexs();

    cylinder.calculateNormalsTriangles();
    cylinder.calculateNormalsVertexs();

    ply_objeto.calculateNormalsTriangles();
    ply_objeto.calculateNormalsVertexs();


    sphere.calculateNormalsTriangles();   // Para modo flat
    sphere.calculateNormalsSphere();

    animacionTaladradora = false;
    //Inicializo la matriz de homrigas
    for(int i = 0; i < 16; i++) {
        //Creamos una hormiga temporal cargando el archivo
        ply_object hormiga("ant.ply");

        //Calculamos las normales para cada una para las luces
        hormiga.calculateNormalsTriangles();
        hormiga.calculateNormalsVertexs();
        ply_matrix.push_back(hormiga);
    }


}

void _gl_widget::tick()
{
    if(animacionTaladradora) {
        light2_move += 0.1f;
        if(light2_move >= 360.0f)
            light2_move -= 360.0f;

        taladradora.animar();
        update();
    }
}

/*****************************************************************************//**
 * Evento tecla pulsada
 *
 *****************************************************************************/

void _gl_widget::keyPressEvent(QKeyEvent *Keyevent)
{
    switch(Keyevent->key()){

    // --- CONTROLES DE SELECCION DE OBJETOS ---
    case Qt::Key_1:Object=OBJECT_TETRAHEDRON;break;
    case Qt::Key_2:Object=OBJECT_CUBE;break;
    case Qt::Key_3:Object=OBJECT_CONE;break;
    case Qt::Key_4:Object=OBJECT_CYLINDER;break;
    case Qt::Key_5:Object=OBJECT_SPHERE;break;
    case Qt::Key_6:Object=OBJECT_PLY;break;
    case Qt::Key_7:Object=OBJECT_DRILL;break;
    case Qt::Key_8:Object=OBJECT_BOARD;break;
    case Qt::Key_9: Object =OBJECT_MATRIX; break;
    case Qt::Key_0: Object =OBJECT_POLIGONO;break;

    // --- CONTROLES DE OPERACIONES EN OBJETOS ---
    case Qt::Key_P:Draw_point=!Draw_point;break;
    case Qt::Key_L:Draw_line=!Draw_line;break;
    case Qt::Key_F:Draw_fill=!Draw_fill;break;
    case Qt::Key_F2:Draw_chess=!Draw_chess;break;
    case Qt::Key_Q:taladradora.change_rot_cabina(-3.0f);break;
    case Qt::Key_W:taladradora.change_rot_cabina(3.0f);break;
    case Qt::Key_S:taladradora.change_rot_brazo(-2.0f);break;
    case Qt::Key_D:taladradora.change_rot_brazo(2.0f);break;
    case Qt::Key_Z:taladradora.change_ext_antebrazo(-0.1f);break;
    case Qt::Key_X:taladradora.change_ext_antebrazo(0.1f);break;
    case Qt::Key_V:taladradora.change_rot_antebrazo(-2.0f);break;
    case Qt::Key_B:taladradora.change_rot_antebrazo(2.0f);break;
    case Qt::Key_G:taladradora.change_rot_taladro(-2.0f);break;
    case Qt::Key_H:taladradora.change_rot_taladro(2.0f);break;

    // --- CONTROLES PERSPECTIVA Y ANIMACION ---
    case Qt::Key_U:
        usar_perspectiva = true;
        change_projection(); // Recalculo la matriz de proyecion
        update();
        break;

    case Qt::Key_I:
        usar_perspectiva = false;
        change_projection();
        update();
        break;

    case Qt::Key_A:animacionTaladradora=!animacionTaladradora;break;

    // --- CONTROLES DE LUCES Y TEXTURAS ---
    case Qt::Key_J:first_light=!first_light;break;
    case Qt::Key_K:second_light=!second_light;break;
    case Qt::Key_M:material_activo = (material_activo + 1) % 4;break;
    case Qt::Key_F1:texture_mode=TEXTURE_OFF;
    case Qt::Key_F3:flat=true;break;//Si se pulsa F3 activamos el modo flat
    case Qt::Key_F4:flat=false;break;//Desactivamos modo flat por lo que se activa modo Gouraud
    case Qt::Key_F5:texture_mode = TEXTURE_NO_LIGHT;
        break;

    case Qt::Key_F6:texture_mode = TEXTURE_FLAT;
        break;

    case Qt::Key_F7:texture_mode = TEXTURE_GOURAUD;
        break;



    case Qt::Key_Left:Observer_angle_y-=ANGLE_STEP;break;
    case Qt::Key_Right:Observer_angle_y+=ANGLE_STEP;break;
    case Qt::Key_Up:Observer_angle_x-=ANGLE_STEP;break;
    case Qt::Key_Down:Observer_angle_x+=ANGLE_STEP;break;
    case Qt::Key_PageUp:Observer_distance*=1.2;break;
    case Qt::Key_PageDown:Observer_distance/=1.2;break;
    }

    update();
}


/*****************************************************************************//**
 * Limpiar ventana
 *
 *
 *
 *****************************************************************************/

void _gl_widget::clear_window()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
}



/*****************************************************************************//**
 * Funcion para definir la transformación de proyeccion
 *
 *
 *
 *****************************************************************************/

void _gl_widget::change_projection()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();


    float ratio = (float)width() / (float)height();

    if (usar_perspectiva) {

        glFrustum(X_MIN * ratio, X_MAX * ratio, Y_MIN, Y_MAX, FRONT_PLANE_PERSPECTIVE, BACK_PLANE_PERSPECTIVE);
    }
    else {

        float scale = Observer_distance / FRONT_PLANE_PERSPECTIVE;


        glOrtho(X_MIN * ratio * scale, X_MAX * ratio * scale,
                Y_MIN * scale, Y_MAX * scale,
                FRONT_PLANE_PERSPECTIVE, BACK_PLANE_PERSPECTIVE);
    }
}



/*****************************************************************************//**
 * Funcion para definir la transformación de vista (posicionar la camara)
 *
 *
 *
 *****************************************************************************/

void _gl_widget::change_observer()
{
    // posicion del observador
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0,0,-Observer_distance);
    glRotatef(Observer_angle_x,1,0,0);
    glRotatef(Observer_angle_y,0,1,0);
}


/*****************************************************************************//**
 * Funcion que dibuja los objetos
 *
 *
 *
 *****************************************************************************/

void _gl_widget::draw_objects()
{
    Axis.draw_line();

    float separation = 45.0f;
    float offset = 1.5f * separation;

    if (texture_mode != TEXTURE_OFF) {
        // Decidir si hay luz y que tipo de sombreado flat o geroaud
        bool lighting = (texture_mode != TEXTURE_NO_LIGHT);
        bool flat_shading = (texture_mode == TEXTURE_FLAT);



        switch (Object) {
        case OBJECT_BOARD: board.draw_texture(lighting, flat_shading); break;
        case OBJECT_CUBE:      cube.draw_texture(lighting, flat_shading); break;
        case OBJECT_SPHERE:    sphere.draw_texture(lighting, flat_shading); break;
        case OBJECT_CYLINDER:  cylinder.draw_texture(lighting, flat_shading); break;
        case OBJECT_CONE:      cone.draw_texture(lighting, flat_shading); break;
        default: break;
        }
    }
    else{
        if (Draw_point){
            glPointSize(5);
            glColor3fv((GLfloat *) &BLACK);
            switch (Object){
            case OBJECT_TETRAHEDRON:Tetrahedron.draw_point();break;
            case OBJECT_CUBE:cube.draw_point();break;
            case OBJECT_PLY:ply_objeto.draw_point();break;
            case OBJECT_CONE:cone.draw_point();break;
            case OBJECT_CYLINDER:cylinder.draw_point();break;
            case OBJECT_SPHERE:sphere.draw_point();break;
            case OBJECT_MATRIX:
                for(int i=0; i<4; i++){
                    for(int j=0; j<4; j++){
                        glPushMatrix();
                        glTranslatef(i*separation - offset, 0.0f, j*separation - offset);
                        int index = i * 4 + j;
                        if(index < ply_matrix.size()){
                            ply_matrix[index].draw_point();
                        }

                        glPopMatrix();
                    }
                }
            break;
            default:break;
            }
        }

        if (Draw_line){
            glLineWidth(3);
            glColor3fv((GLfloat *) &MAGENTA);
            switch (Object){
            case OBJECT_TETRAHEDRON:Tetrahedron.draw_line();break;
            case OBJECT_CUBE:cube.draw_line();break;
            case OBJECT_PLY:ply_objeto.draw_line();break;
            case OBJECT_CONE:cone.draw_line();break;
            case OBJECT_CYLINDER:cylinder.draw_line();break;
            case OBJECT_SPHERE:sphere.draw_line();break;
            case OBJECT_DRILL:taladradora.draw(flat);break;
            case OBJECT_POLIGONO:poligono.draw_line();break;
            case OBJECT_MATRIX:
                for(int i=0; i<4; i++){
                    for(int j=0; j<4; j++){
                        glPushMatrix();
                        glTranslatef(i*separation - offset, 0.0f, j*separation - offset);
                        int index = i * 4 + j;
                        if(index < ply_matrix.size()){
                            ply_matrix[index].draw_line();
                        }
                        glPopMatrix();
                    }
                }
                break;
            default:break;
            }
        }

        if (Draw_fill){

            switch (Object){
            case OBJECT_TETRAHEDRON:Tetrahedron.draw_fill(flat,0.8f, 0.8f, 0.8f);break;
            case OBJECT_CUBE:cube.draw_fill(flat,0.8f, 0.8f, 0.8f);break;
            case OBJECT_PLY:ply_objeto.draw_fill(flat,0.8f, 0.8f, 0.8f);break;
            case OBJECT_CONE:cone.draw_fill(flat,0.8f, 0.8f, 0.8f);break;
            case OBJECT_CYLINDER:cylinder.draw_fill(flat,0.8f, 0.8f, 0.8f);break;
            case OBJECT_SPHERE:sphere.draw_fill(flat,0.8f, 0.8f, 0.8f);break;
            case OBJECT_DRILL:taladradora.draw(flat);break;
            case OBJECT_POLIGONO:poligono.draw_fill(flat,0.8f,0.8f,0.8f);break;
            case OBJECT_MATRIX:
                for(int i=0; i<4; i++){
                    for(int j=0; j<4; j++){
                        glPushMatrix();
                        glTranslatef(i*separation - offset, 0.0f, j*separation - offset);
                        int index = i * 4 + j;
                        if(index < ply_matrix.size()){
                            ply_matrix[index].draw_fill(flat,0.8f,0.8f,0.8f);
                        }
                        glPopMatrix();
                    }
                }
                break;

            default:break;
            }
        }
        if (Draw_chess) {
            switch (Object){
            case OBJECT_TETRAHEDRON:Tetrahedron.draw_chess();break;
            case OBJECT_CUBE:cube.draw_chess();break;
            case OBJECT_PLY:ply_objeto.draw_chess();break;
            case OBJECT_CONE:cone.draw_chess();break;
            case OBJECT_CYLINDER:cylinder.draw_chess();break;
            case OBJECT_SPHERE:sphere.draw_chess();break;
            case OBJECT_DRILL:taladradora.draw(flat);break;
            case OBJECT_MATRIX:
                for(int i=0; i<4; i++){
                    for(int j=0; j<4; j++){
                        glPushMatrix();
                        glTranslatef(i*separation - offset, 0.0f, j*separation - offset);
                        int index = i * 4 + j;
                        if(index < ply_matrix.size()){
                            ply_matrix[index].draw_chess();
                        }
                        glPopMatrix();
                    }
                }
                break;
            default:break;
            }
        }
    }
}


/*****************************************************************************//**
 * Evento de dibujado
 *
 *
 *
 *****************************************************************************/

void _gl_widget::paintGL()
{
    clear_window();
    change_projection();
    change_observer();
    bool alguna_luz = first_light || second_light;
    if(alguna_luz){
        glEnable(GL_LIGHTING);
    }
    else{
        glDisable(GL_LIGHTING);
    }

    //LUZ 0
    if(first_light){

        GLfloat light0_pos[]     = {0.0f, 0.0f, -1.0f, 0.0f};
        GLfloat light0_diffuse[] = {1.5f, 1.5f, 1.5f, 1.0f};   // intensa pero no exagerada
        GLfloat light0_specular[]= {1.5f, 1.5f, 1.5f, 1.0f};   // intensa pero mas natural
        GLfloat light0_ambient[] = {0.1f, 0.1f, 0.1f, 1.0f};   // luz ambiental minima

        glEnable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_POSITION, light0_pos);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);
        glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    }
    else{
        glDisable(GL_LIGHT0);
    }
    if(second_light){

        float y = 1.0f;      // altura de la luz
        float x = 2.0f * cos(light2_move); // light2_move se incrementa en el timer
        float z = 2.0f * sin(light2_move);

        GLfloat light1_pos[] = {x, y, z, 1.0f}; // posicion dinamica de la luz
        GLfloat light1_diffuse[] = {1.0f, 0.0f, 1.0f, 1.0f}; // magenta intenso
        GLfloat light1_specular[] = {1.0f, 0.0f, 1.0f, 1.0f};
        GLfloat light1_ambient[] = {0.1f, 0.0f, 0.1f, 1.0f}; // un poco ambiental

        glEnable(GL_LIGHT1);
        glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diffuse);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light1_specular);
        glLightfv(GL_LIGHT1, GL_AMBIENT, light1_ambient);
    }
    else{
        glDisable(GL_LIGHT1);
    }
    if(material_activo == 0){
        glEnable(GL_COLOR_MATERIAL);
    } else {
        glDisable(GL_COLOR_MATERIAL);

        Material M = material_oro;
        switch(material_activo){
        case 1: M = material_oro; break;
        case 2: M = material_plastico; break;
        case 3: M = material_cobre; break;
        default: material_activo = 0; break;
        }

        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  M.ambient);
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  M.diffuse);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, M.specular);
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, M.shine);
    }
    draw_objects();
}



/*****************************************************************************//**
 * Evento de cambio de tamaño de la ventana
 *
 *
 *
 *****************************************************************************/

void _gl_widget::resizeGL(int Width1, int Height1)
{
    glViewport(0,0,Width1,Height1);
    change_projection();
}


/*****************************************************************************//**
 * Inicialización de OpenGL
 *
 *
 *
 *****************************************************************************/

void _gl_widget::initializeGL()
{
    //INIZIALIZAR FUNCIONES
    initializeOpenGLFunctions();
    const GLubyte* strm;

    strm = glGetString(GL_VENDOR);
    std::cerr << "Vendor: " << strm << "\n";
    strm = glGetString(GL_RENDERER);
    std::cerr << "Renderer: " << strm << "\n";
    strm = glGetString(GL_VERSION);
    std::cerr << "OpenGL Version: " << strm << "\n";

    if (strm[0] == '1'){
        std::cerr << "Only OpenGL 1.X supported!\n";
        exit(-1);
    }

    strm = glGetString(GL_SHADING_LANGUAGE_VERSION);
    std::cerr << "GLSL Version: " << strm << "\n";

    int Max_texture_size=0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &Max_texture_size);
    std::cerr << "Max texture size: " << Max_texture_size << "\n";

    glClearColor(1.0,1.0,1.0,1.0);
    glEnable(GL_DEPTH_TEST);



    //     CODIGO TIMER PARA ANIMAR TALADRADORA
    Timer = new QTimer(this);
    Timer->setInterval(16); // Pongo 16ms ( aprox 60 FPS)
    connect(Timer, SIGNAL(timeout()), this, SLOT(tick()));
    Timer->start();


    //     SETUP DE LUCES Y MATERIALES

    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    material_oro = {
        {0.24725, 0.1995, 0.0745, 1.0},
        {0.75164, 0.60648, 0.22648, 1.0},
        {0.628281, 0.555802, 0.366065, 1.0},
        51.2
    };

    material_plastico = {
        {0.0, 0.0, 0.0, 1.0},
        {0.55, 0.55, 0.55, 1.0},
        {0.70, 0.70, 0.70, 1.0},
        32.0
    };

    material_cobre = {
        // ambient
        {0.19125f, 0.0735f, 0.0225f, 1.0f},
        // diffuse
        {0.7038f, 0.27048f, 0.0828f, 1.0f},
        // specular
        {0.256777f, 0.137622f, 0.086014f, 1.0f},
        // shininess
        12.8f
    };


    //    CARGA DE TEXTURA
    GLuint texture_id_tablero; // Nombre temporal
    glGenTextures(1, &texture_id_tablero);
    glBindTexture(GL_TEXTURE_2D, texture_id_tablero);

    QString File_name("dia_8192.jpg"); // Tu archivo
    QImage Image;
    QImageReader Reader(File_name);
    Reader.setAutoTransform(true);
    Image = Reader.read();

    if (Image.isNull()) {
        QMessageBox::information(this, QGuiApplication::applicationDisplayName(),
                                 tr("Cannot load %1.").arg(QDir::toNativeSeparators(File_name)));
        exit(-1);
    }

    Image = Image.mirrored();
    Image = Image.convertToFormat(QImage::Format_RGB888);

    // Parámetros de la textura
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);

    //Pasamos la imagen a OpenGL
    glTexImage2D(GL_TEXTURE_2D, 0, 3, Image.width(), Image.height(), 0, GL_RGB, GL_UNSIGNED_BYTE, Image.bits());


    // Asignamos el ID generado a la variable publica del objeto board
    board.texture_id = texture_id_tablero;

    Observer_angle_x=0;
    Observer_angle_y=0;
    Observer_distance=DEFAULT_DISTANCE;

    Draw_point=false;
    Draw_line=true;
    Draw_fill=false;
    Draw_chess=false;
}

// Manejamos el evento de hacer un MousePress
void _gl_widget::mousePressEvent(QMouseEvent *event)
{

    if (event->buttons() & Qt::LeftButton) {
        click_x = event->x();
        click_y = event->y();
    }

    if (event->buttons() & Qt::RightButton) {
        pick(event->x(), event->y());
    }
}

// Manejamos el evento de mover raton
void _gl_widget::mouseMoveEvent(QMouseEvent *event)
{
    // Solo si el botón IZQUIERDO está pulsado mientras movemos
    if (event->buttons() & Qt::LeftButton) {

        // Calcular cuanto se ha movido con respecto a la posicion anterior
        int dx = event->x() - click_x;
        int dy = event->y() - click_y;

        // Actualizamos angulos
        Observer_angle_y += dx * 0.5f;
        Observer_angle_x += dy * 0.5f;

        // Actualizamos la posición "anterior" para el siguiente calculo
        click_x = event->x();
        click_y = event->y();

        // Redibujar
        update();
    }
}

// Manejamos el evento para la rueda del raton
void _gl_widget::wheelEvent(QWheelEvent *event)
{

    int delta = event->angleDelta().y();

    if (delta > 0) {
        // Rueda hacia adelante provoca acercar (Disminuir distancia)
        Observer_distance *= 0.9f;
    } else {
        // Rueda hacia detras provoca alejar (Aumentar distancia)
        Observer_distance *= 1.1f;
    }

    update();
}


void _gl_widget::pick(int x, int y)
{
    makeCurrent();

    //Aqui mapeo el raton a pixeles reales (High DPI) e invierto la Y para que OpenGL
    //lea el punto exacto donde pincho
    qreal ratio = devicePixelRatio();

    // El tamaño de la ventana (device window)
    int Window_width  = width() * ratio;
    int Window_height = height() * ratio;

    // Las coordenadas del ratón (mouse coordinates)
    int Selection_position_x = x * ratio;
    // Invertimos la Y porque OpenGL cuenta desde abajo y el ratón desde arriba
    int Selection_position_y = Window_height - (y * ratio);

    /*************************/
        //DEFINIMOS FBO
    /*************************/



    //Aqui creaemos y activamos el frame buffer(FBO)
    GLuint FBO;
    glGenFramebuffers(1, &FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);


    /*************************/
    //CONFIGURAMOS TEXTURA DE COLOR
    /*************************/

    GLuint Color_texture;
    glGenTextures(1,&Color_texture);
    glBindTexture(GL_TEXTURE_2D,Color_texture);
    glTexStorage2D(GL_TEXTURE_2D,1,GL_RGBA8, Window_width,Window_height);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);


    /*************************/
    //CONFIGURAMOS TEXTURA DE PROFUNDIDAD
    /*************************/


    GLuint Depth_texture;
    glGenTextures(1,&Depth_texture);
    glBindTexture(GL_TEXTURE_2D,Depth_texture);
    // Float
    glTexStorage2D(GL_TEXTURE_2D,1,GL_DEPTH_COMPONENT24, Window_width,Window_height);

    /*************************/
    //ADJUNTAMOS TEXTURAS AL FBO
    /*************************/

    glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,Color_texture,0);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,Depth_texture,0);

    static const GLenum Draw_buffers[]={GL_COLOR_ATTACHMENT0};
    glDrawBuffers(1,Draw_buffers);

    glViewport(0, 0, Window_width, Window_height);
    change_projection();
    change_observer();

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    /*************************/

    // dibujar escena para seleccion

    /*************************/
    switch(Object) {
    case OBJECT_TETRAHEDRON: Tetrahedron.draw_selection(); break;
    case OBJECT_CUBE:        cube.draw_selection(); break;
    case OBJECT_SPHERE:      sphere.draw_selection(); break;
    case OBJECT_CYLINDER:    cylinder.draw_selection(); break;
    case OBJECT_CONE:        cone.draw_selection(); break;
    case OBJECT_PLY:         ply_objeto.draw_selection(); break;
    case OBJECT_BOARD:       board.draw_selection(); break;

    case OBJECT_MATRIX:
        float separation = 45.0f;
        float offset_grid = 1.5f * separation;

        for(int i=0; i<4; i++){
            for(int j=0; j<4; j++){
                glPushMatrix();
                // Ponemos cada hormiga en su sitio a la hora de hacer el draw_selection(igual que en draw_objects)
                glTranslatef(i*separation - offset_grid, 0.0f, j*separation - offset_grid);

                int index = i * 4 + j;
                if(index < ply_matrix.size()){
                    // Cada hormiga usa un rango de 100.000 para sus triangulos
                    //Esto es porq cada hormiga tiene su triangulo 1,2,3,4 entonces para q no se solapen
                    //Entonces usamos un salto de 100.000 para que cada hormiga tenga su propio rango de IDs y no se solapen.
                    //Por lo q en ejemplo: la hormiga 0 usa 0-99.999, la hormiga 1 usa 100.000-199.999.... etc.
                    // Luego, con 'id / 100000' sabremos q hormiga es y con 'id % 100000' q triángulo hemos pinchado.
                    ply_matrix[index].draw_selection(index * 100000);
                }
                glPopMatrix();
            }
        }
    break;

    }

    /*************************/
    //  LEEMOS EL PIXEL
    /*************************/
    int Color;
    glReadBuffer(GL_COLOR_ATTACHMENT0);
    glPixelStorei(GL_PACK_ALIGNMENT,1);
    glReadPixels(Selection_position_x,Selection_position_y,1,1,GL_RGBA,GL_UNSIGNED_BYTE,&Color);


    /*************************/

    // convertir de RGB a identificador

    // actualizar el identificador de la parte seleccionada en el objeto

    /*************************/

    //Reconstruir ID, aqui reconstruyo luego el ID del triangulo "juntando" los bytes RGB con desplazamientos de bits.
    unsigned char r = (Color & 0x000000FF);
    unsigned char g = (Color & 0x0000FF00) >> 8;
    unsigned char b = (Color & 0x00FF0000) >> 16;


    int id = (r << 16) | (g << 8) | b;

    // Si el color es blanco, es que he pinchado en el fondo
    if ((Color & 0x00FFFFFF) == 0x00FFFFFF) {
        id = -1;
    }

    /*************************/
    // ASIGNAMOS IDS A OBJETOS
    /*************************/
    switch(Object) {
    case OBJECT_TETRAHEDRON: Tetrahedron.selected_triangle = id; break;
    case OBJECT_CUBE:        cube.selected_triangle = id; break;
    case OBJECT_SPHERE:      sphere.selected_triangle = id; break;
    case OBJECT_CYLINDER:    cylinder.selected_triangle = id; break;
    case OBJECT_CONE:        cone.selected_triangle = id; break;
    case OBJECT_PLY:         ply_objeto.selected_triangle = id; break;
    case OBJECT_MATRIX:
        // Primero limpiamos todas las hormigas para borrar el triangulo anterior
        for(auto &h : ply_matrix) h.selected_triangle = -1;

        if (id != -1) {
            int num_hormiga = id / 100000;  // Sacamos el indice de que hormiga es (0-15)
            int id_triangulo = id % 100000; // Sacamos el numero del triangulo real

            if(num_hormiga >= 0 && num_hormiga < ply_matrix.size()){
                ply_matrix[num_hormiga].selected_triangle = id_triangulo;
            }
        }
        break;
    default: break;
    }

    glDeleteTextures(1,&Color_texture);
    glDeleteTextures(1,&Depth_texture);
    glDeleteFramebuffers(1,&FBO);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER,defaultFramebufferObject());
    glViewport(0, 0, width()*ratio, height()*ratio);

    update();
}
