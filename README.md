# TinyCG

TinyCG is an utility library for Computer Graphics. It is written in C89 (ANSI
C) without dependencies and distributed under the zlib license.

TinyCG is a single-header library. To use it in your project, you must do this
in at least one source file:

```c
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"
```

By default, TinyCG does not have any dependencies. This means that you need to
provide your own custom allocators (see the `TCG_Data` memeber
`increaseCapacity` in `TinyCG.h`). If you want to use a default allocator that
is based on `malloc`, you can define `TINYCG_USE_STDLIB` before
`TINYCG_IMPLEMENTATION`. To add new data, you can just use `TCG_AppendData`.

# Features

- Clipping for lines and triangles with the view frustum.
- Face culling.
- Basic matrix transformations.
- Sorting triangles by depth.
- Mesh triangulation.
- Polygon rasterization with affine or perspective-correct texture mapping.

# Usage

A typical usage of TinyCG:

```c
#define TINYCG_USE_STDLIB
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"

typedef float Vec2[2];
typedef float Vec3[3];

typedef struct {
    Vec3 pos;
    Vec3 color;
    Vec2 uv;
} Vertex;

extern const Vertex *vertex_data;
extern const size_t vertex_data_size;

int main(void) {
    TCG_Data data = TCG_BaseData(
                        TCG_TRIANGLE, 
                        sizeof(Vertex) / sizeof(float), 
                        offsetof(Vertex, pos) / sizeof(float)
                        );
    
    TCG_AppendData(&data, vertex_data, vertex_data_size);
    
    TCG_Mat4 projection;
    
    TCG_Perspective(projection, TCG_Radians(45.0f), 1.77f, 0.1f, 10.0f);
    
    TCG_Transform(&data, projection);
    TCG_SmartClipping(&data);
    TCG_ApplyProjection(&data);
    TCG_ScaleToScreenSize(&data, 1280, 720);
    TCG_CullFaces(&data, TCG_BACKFACE);
    TCG_SortByDepth(&data);
    
    render_to_screen(&data); 

    TCG_FreeData(&data);

    return 0;
}
```

This repository contains the two following examples:
- [example.c](/example.c): Basic SDL3 example.
- [example2.c](/example2.c): Basic SDL3 example with use of the rendering functions.
# API Reference

## Header files

- [TinyCG.h](#file-tinycgh)

## File TinyCG.h





## Structures and Types

| Type | Name |
| ---: | :--- |
| struct | [**TCG\_Data**](#struct-tcg_data) <br> |
| typedef struct [**TCG\_Data**](#struct-tcg_data) | [**TCG\_Data**](#typedef-tcg_data)  <br> |
| typedef float | [**TCG\_Mat4**](#typedef-tcg_mat4)  <br> |
| typedef unsigned int | [**TCG\_Uint**](#typedef-tcg_uint)  <br> |
| typedef float | [**TCG\_Vec3**](#typedef-tcg_vec3)  <br> |

## Functions

| Type | Name |
| ---: | :--- |
|  int | [**TCG\_AppendData**](#function-tcg_appenddata) ([**TCG\_Data**](#struct-tcg_data) \*data, const void \*p, [**TCG\_Uint**](#typedef-tcg_uint) num\_points) <br>_Append N points to the vertex vector in a_ [_**TCG\_Data**_](#struct-tcg_data)_._ |
|  void | [**TCG\_ApplyProjection**](#function-tcg_applyprojection) (const [**TCG\_Data**](#struct-tcg_data) \*data) <br>_Divide the position vector by w for all vertices._ |
|  [**TCG\_Data**](#struct-tcg_data) | [**TCG\_BaseData**](#function-tcg_basedata) ([**TCG\_Uint**](#typedef-tcg_uint) polygon\_type, [**TCG\_Uint**](#typedef-tcg_uint) stride, [**TCG\_Uint**](#typedef-tcg_uint) position\_offset) <br>_Create a data type with the specified arguments._ |
|  int | [**TCG\_ComparePolygonsDepth**](#function-tcg_comparepolygonsdepth) (const [**TCG\_Data**](#struct-tcg_data) \*data, [**TCG\_Uint**](#typedef-tcg_uint) p1, [**TCG\_Uint**](#typedef-tcg_uint) p2) <br>_Compare the average depth of two polygons._ |
|  void | [**TCG\_CullFaces**](#function-tcg_cullfaces) ([**TCG\_Data**](#struct-tcg_data) \*data, int flags) <br>_Cull triangle backfaces or frontfaces._ |
|  void | [**TCG\_DumbClipping**](#function-tcg_dumbclipping) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Remove polygons that contains at least a point outsite the view frustum._ |
|  void | [**TCG\_FreeData**](#function-tcg_freedata) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Free the memory used by the float vector raw._ |
|  int | [**TCG\_IsSortedByDepth**](#function-tcg_issortedbydepth) (const [**TCG\_Data**](#struct-tcg_data) \*data) <br>_Verify if the polygons are sorted by depth._ |
|  void | [**TCG\_Mat4Identity**](#function-tcg_mat4identity) ([**TCG\_Mat4**](#typedef-tcg_mat4) m) <br>_Set a matrix to the identity matrix._ |
|  void | [**TCG\_Mat4Mul**](#function-tcg_mat4mul) (const [**TCG\_Mat4**](#typedef-tcg_mat4) a, [**TCG\_Mat4**](#typedef-tcg_mat4) b) <br>_Compute the product of two matrices._ |
|  void | [**TCG\_Mat4Perspective**](#function-tcg_mat4perspective) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, float fov\_y, float ratio, float near, float far) <br>_Compute a perspective matrix with the given parameters._ |
|  void | [**TCG\_Mat4RotateX**](#function-tcg_mat4rotatex) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, float angle) <br>_Set a matrix to rotation matrix around the X axis._ |
|  void | [**TCG\_Mat4RotateXMul**](#function-tcg_mat4rotatexmul) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, float angle) <br> |
|  void | [**TCG\_Mat4RotateY**](#function-tcg_mat4rotatey) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, float angle) <br>_Set a matrix to rotation matrix around the Y axis._ |
|  void | [**TCG\_Mat4RotateYMul**](#function-tcg_mat4rotateymul) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, float angle) <br> |
|  void | [**TCG\_Mat4RotateZ**](#function-tcg_mat4rotatez) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, float angle) <br>_Set a matrix to rotation matrix around the Z axis._ |
|  void | [**TCG\_Mat4RotateZMul**](#function-tcg_mat4rotatezmul) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, float angle) <br> |
|  void | [**TCG\_Mat4Scale**](#function-tcg_mat4scale) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, [**TCG\_Vec3**](#typedef-tcg_vec3) scale) <br>_Set a matrix to scaling matrix._ |
|  void | [**TCG\_Mat4ScaleMul**](#function-tcg_mat4scalemul) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, [**TCG\_Vec3**](#typedef-tcg_vec3) scale) <br> |
|  void | [**TCG\_Mat4Translate**](#function-tcg_mat4translate) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, [**TCG\_Vec3**](#typedef-tcg_vec3) position) <br>_Set a matrix to translation matrix._ |
|  void | [**TCG\_Mat4TranslateMul**](#function-tcg_mat4translatemul) ([**TCG\_Mat4**](#typedef-tcg_mat4) m, [**TCG\_Vec3**](#typedef-tcg_vec3) position) <br> |
|  float | [**TCG\_Radians**](#function-tcg_radians) (float x) <br>_Convert an angle from degrees to radians._ |
|  void | [**TCG\_RenderAffine**](#function-tcg_renderaffine) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Render all polygons with affine texture mapping._ |
|  void | [**TCG\_RenderPerspective**](#function-tcg_renderperspective) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Render all polygons with perspective-correct texture mapping._ |
|  void | [**TCG\_RenderWireframe**](#function-tcg_renderwireframe) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Render all polygons with wireframe mode._ |
|  void | [**TCG\_ResetW**](#function-tcg_resetw) (const [**TCG\_Data**](#struct-tcg_data) \*data) <br>_Reset the homogenous value w to 1.0f._ |
|  void | [**TCG\_ScaleToScreenSize**](#function-tcg_scaletoscreensize) (const [**TCG\_Data**](#struct-tcg_data) \*data, [**TCG\_Uint**](#typedef-tcg_uint) w, [**TCG\_Uint**](#typedef-tcg_uint) h) <br>_Transform the normalized position vectors to screen space._ |
|  int | [**TCG\_SmartClipping**](#function-tcg_smartclipping) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Clip polygons by intersecting and splitting them with the view frustum planes._ |
|  int | [**TCG\_SortByDepth**](#function-tcg_sortbydepth) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Sort polygons by depth._ |
|  void | [**TCG\_Transform**](#function-tcg_transform) (const [**TCG\_Data**](#struct-tcg_data) \*data, const [**TCG\_Mat4**](#typedef-tcg_mat4) m) <br>_Transform the vertices in the data by using a matrix transforation._ |
|  void | [**TCG\_Triangulate**](#function-tcg_triangulate) ([**TCG\_Data**](#struct-tcg_data) \*data) <br>_Triangulate a mesh._ |

## Macros

| Type | Name |
| ---: | :--- |
| define  | [**TCG\_BACKFACE**](#define-tcg_backface)  0<br> |
| define  | [**TCG\_FRONTFACE**](#define-tcg_frontface)  1<br> |
| define  | [**TCG\_LINE**](#define-tcg_line)  2<br> |
| define  | [**TCG\_NULL**](#define-tcg_null)  (0)<br> |
| define  | [**TCG\_QUAD**](#define-tcg_quad)  4<br> |
| define  | [**TCG\_TRIANGLE**](#define-tcg_triangle)  3<br> |

## Structures and Types Documentation

### struct `TCG_Data`


Variables:

-  [**TCG\_Uint**](#typedef-tcg_uint) capacity  

-  int(\* increaseCapacity  <br>_If capacity &gt; len, a function can call_ [_**increaseCapacity()**_](#variable-increasecapacity)_ to be able to handle more data. The first argument is the struct that called the function and the second argument is the new expected capacity. Returns 0 if it fails to allocate of more data._

-  [**TCG\_Uint**](#typedef-tcg_uint) len  <br>_The number of vertices the data contains._

-  [**TCG\_Uint**](#typedef-tcg_uint) polygon_type  <br>_The number of points of the polygon that the data uses._

-  [**TCG\_Uint**](#typedef-tcg_uint) position_offset  <br>_The offset from the vertex start of the position vector in floats._

-  void(\* putPixel  <br>_The first argument is userdata and the second argument is a pointer to the vertex data._

-  float \* raw  <br>_Raw is a dynamic array of vertices with size (capacity \* stride) in floats._

-  [**TCG\_Uint**](#typedef-tcg_uint) stride  <br>_The number of floats that your data type has._

-  void \* userdata  

-  float \* w  <br>_w is a dynamic array with size capacity in floats._

### typedef `TCG_Data`

```c
typedef struct TCG_Data TCG_Data;
```

### typedef `TCG_Mat4`

```c
typedef float TCG_Mat4[16];
```

### typedef `TCG_Uint`

```c
typedef unsigned int TCG_Uint;
```

### typedef `TCG_Vec3`

```c
typedef float TCG_Vec3[3];
```


## Functions Documentation

### function `TCG_AppendData`

_Append N points to the vertex vector in a_ [_**TCG\_Data**_](#struct-tcg_data)_._
```c
int TCG_AppendData (
    TCG_Data *data,
    const void *p,
    TCG_Uint num_points
) 
```


Copies the num\_points in p to the end of the vertex vector and sets the w value to 1.0f. It may increase capacity.

The funcion will fail if it fails to increase the capacity.



**Parameters:**


* `data` data. 
* `p` an array with num\_points vertices. 
* `num_points` the number of points in the array. 


**Returns:**

1 at success, 0 at failure.
### function `TCG_ApplyProjection`

_Divide the position vector by w for all vertices._
```c
void TCG_ApplyProjection (
    const TCG_Data *data
) 
```


**Parameters:**


* `data` data.


**See also:** [**TCG\_ScaleToScreenSize**](#function-tcg_scaletoscreensize)
### function `TCG_BaseData`

_Create a data type with the specified arguments._
```c
TCG_Data TCG_BaseData (
    TCG_Uint polygon_type,
    TCG_Uint stride,
    TCG_Uint position_offset
) 
```


By default, the non-specified members of the data are NULL or 0. If TINYCG\_USE\_STDLIB is set, then increaseCapacity is set to a default allocator based on malloc.



**Parameters:**


* `polygon_type` the number of points the polygon has. For convenience, the API has flags such as TCG\_LINE, TCG\_TRIANGLE and TCG\_QUAD. 
* `stride` the number of floats the vertex has. 
* `position_offset` the offset from the start of the position vector (x, y, z) in floats. 


**Returns:**

a [**TCG\_Data**](#struct-tcg_data) struct set with the specified values.
### function `TCG_ComparePolygonsDepth`

_Compare the average depth of two polygons._
```c
int TCG_ComparePolygonsDepth (
    const TCG_Data *data,
    TCG_Uint p1,
    TCG_Uint p2
) 
```


**Parameters:**


* `data` data. 
* `p1` the start vertex index of the first polygon. 
* `p2` the start vertex index of the second polygon. 


**Return value:**


* `-1` if the average depth of the first polygon is less than the average depth of the second polygon. 
* `0` if the average depth of both polygons are equal. 
* `1` if the average depth of the first polygon is greater than the average depth of the second polygon.
### function `TCG_CullFaces`

_Cull triangle backfaces or frontfaces._
```c
void TCG_CullFaces (
    TCG_Data *data,
    int flags
) 
```


This function only works with triangles.

This function can be called only after the projection was applied to the vertices (TCG\_ApplyProjection) and it was scaled to the screen space (TCG\_ScaleToScreenSize).



**Parameters:**


* `data` data. 
* `flags` flags (TCG\_BACKFACE or TCG\_FRONTFACE).


**See also:** [**TCG\_DumbClipping**](#function-tcg_dumbclipping)

**See also:** [**TCG\_SmartClipping**](#function-tcg_smartclipping)
### function `TCG_DumbClipping`

_Remove polygons that contains at least a point outsite the view frustum._
```c
void TCG_DumbClipping (
    TCG_Data *data
) 
```


**Parameters:**


* `data` data.


**See also:** [**TCG\_SmartClipping**](#function-tcg_smartclipping)

**See also:** [**TCG\_CullFaces**](#function-tcg_cullfaces)
### function `TCG_FreeData`

_Free the memory used by the float vector raw._
```c
void TCG_FreeData (
    TCG_Data *data
) 
```


This function can be used only if TINYCG\_USE\_STDLIB is defined. It frees the memory allocated by the default allocator.



**Parameters:**


* `data` data.
### function `TCG_IsSortedByDepth`

_Verify if the polygons are sorted by depth._
```c
int TCG_IsSortedByDepth (
    const TCG_Data *data
) 
```


**Parameters:**


* `data` data. 


**Returns:**

1 if the polygons are sorted by depth, 0 otherwise.
### function `TCG_Mat4Identity`

_Set a matrix to the identity matrix._
```c
void TCG_Mat4Identity (
    TCG_Mat4 m
) 
```


**Parameters:**


* `m` matrix.
### function `TCG_Mat4Mul`

_Compute the product of two matrices._
```c
void TCG_Mat4Mul (
    const TCG_Mat4 a,
    TCG_Mat4 b
) 
```


Computes the a \* b and saves the value to b.



**Parameters:**


* `a` matrix. 
* `b` matrix.
### function `TCG_Mat4Perspective`

_Compute a perspective matrix with the given parameters._
```c
void TCG_Mat4Perspective (
    TCG_Mat4 m,
    float fov_y,
    float ratio,
    float near,
    float far
) 
```


**Parameters:**


* `m` matrix. 
* `fov_y` vertical field of view. 
* `ratio` the width over height ratio. 
* `near` the near plane. 
* `far` the far plane.
### function `TCG_Mat4RotateX`

_Set a matrix to rotation matrix around the X axis._
```c
void TCG_Mat4RotateX (
    TCG_Mat4 m,
    float angle
) 
```


**Parameters:**


* `m` matrix. 
* `angle` angle.
### function `TCG_Mat4RotateXMul`

```c
void TCG_Mat4RotateXMul (
    TCG_Mat4 m,
    float angle
) 
```

### function `TCG_Mat4RotateY`

_Set a matrix to rotation matrix around the Y axis._
```c
void TCG_Mat4RotateY (
    TCG_Mat4 m,
    float angle
) 
```


**Parameters:**


* `m` matrix. 
* `angle` angle.
### function `TCG_Mat4RotateYMul`

```c
void TCG_Mat4RotateYMul (
    TCG_Mat4 m,
    float angle
) 
```

### function `TCG_Mat4RotateZ`

_Set a matrix to rotation matrix around the Z axis._
```c
void TCG_Mat4RotateZ (
    TCG_Mat4 m,
    float angle
) 
```


**Parameters:**


* `m` matrix. 
* `angle` angle.
### function `TCG_Mat4RotateZMul`

```c
void TCG_Mat4RotateZMul (
    TCG_Mat4 m,
    float angle
) 
```

### function `TCG_Mat4Scale`

_Set a matrix to scaling matrix._
```c
void TCG_Mat4Scale (
    TCG_Mat4 m,
    TCG_Vec3 scale
) 
```


**Parameters:**


* `m` matrix. 
* `scale` scale.
### function `TCG_Mat4ScaleMul`

```c
void TCG_Mat4ScaleMul (
    TCG_Mat4 m,
    TCG_Vec3 scale
) 
```

### function `TCG_Mat4Translate`

_Set a matrix to translation matrix._
```c
void TCG_Mat4Translate (
    TCG_Mat4 m,
    TCG_Vec3 position
) 
```


**Parameters:**


* `m` matrix. 
* `position` position.
### function `TCG_Mat4TranslateMul`

```c
void TCG_Mat4TranslateMul (
    TCG_Mat4 m,
    TCG_Vec3 position
) 
```

### function `TCG_Radians`

_Convert an angle from degrees to radians._
```c
float TCG_Radians (
    float x
) 
```


**Parameters:**


* `x` the angle in degrees. 


**Returns:**

the angle in radians.
### function `TCG_RenderAffine`

_Render all polygons with affine texture mapping._
```c
void TCG_RenderAffine (
    TCG_Data *data
) 
```


**Parameters:**


* `data` data.
### function `TCG_RenderPerspective`

_Render all polygons with perspective-correct texture mapping._
```c
void TCG_RenderPerspective (
    TCG_Data *data
) 
```


**Parameters:**


* `data` data.
### function `TCG_RenderWireframe`

_Render all polygons with wireframe mode._
```c
void TCG_RenderWireframe (
    TCG_Data *data
) 
```


**Parameters:**


* `data` data.
### function `TCG_ResetW`

_Reset the homogenous value w to 1.0f._
```c
void TCG_ResetW (
    const TCG_Data *data
) 
```


**Parameters:**


* `data` data.
### function `TCG_ScaleToScreenSize`

_Transform the normalized position vectors to screen space._
```c
void TCG_ScaleToScreenSize (
    const TCG_Data *data,
    TCG_Uint w,
    TCG_Uint h
) 
```


The convention is that (0, 0) is on the top left of the screen, so it inverts the Y-axis.



**Parameters:**


* `data` data. 
* `w` the width of the screen. 
* `h` the height of the screen.


**See also:** [**TCG\_ApplyProjection**](#function-tcg_applyprojection)
### function `TCG_SmartClipping`

_Clip polygons by intersecting and splitting them with the view frustum planes._
```c
int TCG_SmartClipping (
    TCG_Data *data
) 
```


This function only works with lines or triangles (TCG\_LINE or TCG\_TRIANGLE). For other types of polygons, it calls TCG\_DumbClipping.

This function must be called before applying the projection with TCG\_ApplyProjection.

It may increase the capacity of the vertex vector.



**Parameters:**


* `data` data. 


**Returns:**

1 at success, 0 at failure.



**See also:** [**TCG\_DumbClipping**](#function-tcg_dumbclipping)

**See also:** [**TCG\_CullFaces**](#function-tcg_cullfaces)
### function `TCG_SortByDepth`

_Sort polygons by depth._
```c
int TCG_SortByDepth (
    TCG_Data *data
) 
```


Intended to be used for renderization with painter's algorithm. It works with any type of polygon.



**Parameters:**


* `data` data. 


**Returns:**

1 at success, 0 at failure.
### function `TCG_Transform`

_Transform the vertices in the data by using a matrix transforation._
```c
void TCG_Transform (
    const TCG_Data *data,
    const TCG_Mat4 m
) 
```


The matrix must be in the column-major format.



**Parameters:**


* `data` data. 
* `m` a valid matrix transformation.
### function `TCG_Triangulate`

_Triangulate a mesh._
```c
void TCG_Triangulate (
    TCG_Data *data
) 
```


This function will change the polygon\_type to TCG\_TRIANGLE afterwards.



**Parameters:**


* `data` data.

## Macros Documentation

### define `TCG_BACKFACE`

```c
#define TCG_BACKFACE 0
```

### define `TCG_FRONTFACE`

```c
#define TCG_FRONTFACE 1
```

### define `TCG_LINE`

```c
#define TCG_LINE 2
```

### define `TCG_NULL`

```c
#define TCG_NULL (0)
```

### define `TCG_QUAD`

```c
#define TCG_QUAD 4
```

### define `TCG_TRIANGLE`

```c
#define TCG_TRIANGLE 3
```


