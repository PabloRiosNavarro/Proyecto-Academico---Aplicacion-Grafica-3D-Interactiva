# 3D OpenGL Viewer (Qt & C++)

Este proyecto es un motor de visualización 3D desarrollado en **C++** utilizando el framework **Qt** y **OpenGL**. Implementa un pipeline gráfico completo que incluye transformación de modelos, iluminación avanzada, texturizado y selección de objetos (picking).

El proyecto fue desarrollado como parte de la asignatura de Informática Gráfica.

## Captura de Pantalla del Programa
<img width="782" height="817" alt="CAPTURA_Programa" src="https://github.com/user-attachments/assets/bbdd79d4-0ca7-4685-b9ed-b9b6b89d3c46" />

## Características Principales

El visualizador incluye las siguientes funcionalidades técnicas:

* **Primitivas 3D:** Renderizado de Tetraedros, Cubos, Conos, Cilindros y Esferas.
* **Carga de Modelos:** Importación de archivos `.ply` (ej. `ant.ply`).
* **Modelo Jerárquico:** Implementación de un objeto complejo animado ("Taladradora") con múltiples grados de libertad (rotación de cabina, brazo, taladro, etc.).
* **Matriz de objetos:** Renderizado de múltiples objetos (matriz de hormigas) optimizado.
* **Iluminación y Materiales:**
    * Sombreado Flat (Plano) y Gouraud (Suave).
    * Múltiples fuentes de luz: Luz direccional blanca y luz puntual magenta animada.
    * Materiales predefinidos: Oro, Plástico y Cobre.
* **Texturas:** Mapeado de texturas con diferentes modos de mezcla (con y sin iluminación).
* **Interacción Avanzada (Picking):** Selección de triángulos individuales o sub-objetos mediante clic derecho, implementado con **FBOs (Frame Buffer Objects)** y codificación de color.
* **Cámara:** Control orbital del observador (rotación, zoom y proyección perspectiva/ortogonal).

## 🎮 Controles y Atajos de Teclado

La aplicación se controla casi totalmente mediante el teclado. Aquí tienes la lista completa de comandos:

### Selección de Objeto a Renderizar
| Tecla | Objeto |
| :--- | :--- |
| `1` | Tetraedro |
| `2` | Cubo |
| `3` | Cono |
| `4` | Cilindro |
| `5` | Esfera |
| `6` | Modelo PLY (Hormiga) |
| `7` | **Modelo Jerárquico (Taladradora)** |
| `8` | Tablero Texturizado |
| `9` | Matriz de Hormigas |
| `0` | Polígono de prueba |

### Modos de Visualización
| Tecla | Acción |
| :--- | :--- |
| `P` | Puntos (Points) |
| `L` | Líneas |
| `F` | Relleno (Solid Fill) |
| `F2` | Patrón Ajedrez (Chess) |
| `U` | Proyección Perspectiva |
| `I` | Proyección Ortogonal |

### Iluminación y Texturas
| Tecla | Acción |
| :--- | :--- |
| `J` | Activar/Desactivar Luz 0 (Blanca estática) |
| `K` | Activar/Desactivar Luz 1 (Magenta animada) |
| `A` | Activar/Desactivar Animación automática de la luz y taladradora |
| `M` | Cambiar Material (Oro -> Plástico -> Cobre -> Defecto) |
| `F1` | Texturas OFF |
| `F3` | Sombreado Flat (Plano) |
| `F4` | Sombreado Gouraud (Suave) |
| `F5` - `F7` | Modos de textura (Sin luz, Flat, Gouraud) |

### Control del Modelo Jerárquico (Taladradora)
Use estas teclas cuando el objeto seleccionado sea el **7 (Taladradora)**:

| Tecla | Movimiento |
| :--- | :--- |
| `Q` / `W` | Rotar Cabina |
| `S` / `D` | Rotar Brazo |
| `Z` / `X` | Extender/Retraer Antebrazo |
| `V` / `B` | Rotar Antebrazo |
| `G` / `H` | Rotar Punta del Taladro |

### Cámara
* **Flechas:** Rotar cámara alrededor del objeto.
* **Re Pág / Av Pág:** Zoom In / Zoom Out.
* **Ratón Izquierdo + Arrastrar:** Rotar vista libremente.
* **Rueda del Ratón:** Zoom.

### Selección (Picking)
* **Click Derecho:** Selecciona un triángulo o sub-objeto específico. El componente seleccionado cambiará de color para indicar la selección.
  
### Picking (Selección)
La selección se realiza mediante un paso de renderizado invisible (Off-screen rendering) utilizando un **Frame Buffer Object (FBO)**. Se asigna un color único a cada triángulo o primitiva; al hacer clic, se lee el color del píxel bajo el cursor (`glReadPixels`) y se decodifica para identificar el ID del objeto seleccionado.

---

## Instalación y Compilación

Este proyecto requiere **Qt 5** o superior y un compilador de C++ compatible.

1.  Clona el repositorio
2.  Abre el archivo `.pro` en **Qt Creator**.
3.  Asegúrate de que el archivo `ant.ply` y la textura `dia_8192.jpg` estén en el directorio de ejecución o en la ruta correcta configurada en el código.
4.  Configura el proyecto (Build) y ejecuta (Run).

## Detalles de Implementación

### Estructura de Clases
* `_gl_widget`: Clase principal que hereda de `QOpenGLWidget`. Maneja el bucle de renderizado, eventos de entrada y configuración del contexto OpenGL.
* `_window`: Contenedor de la interfaz gráfica.
* `Objects`: Clases para cada tipo de geometría (Cube, Sphere, PlyObject, etc.).


