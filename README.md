# TinyCG

TinyCG is an utility single header library for Computer Graphics. It is written
in C89 (ANSI C) without dependencies (not even C standard library) and is
distributed under the zlib license. This library supports arbitrary vertex
structs through an abstraction called TCG\_Data. See more about this at the
[example section](#example).

![Cube rendered with TinyCG](screenshots/cube.png)
A cube rendered with TinyCG (see the source code [here](example2.c)).

# Features

- Works with any vertex structure made of floats.
- Clipping polygons against the view frustum.
- Face culling.
- Basic matrix transformations.
- Sorting polygons by average depth.
- Mesh triangulation.
- Polygon rasterization with affine or perspective-correct texture mapping.
- Wireframe rendering.

# Usage

To use it in your project, you must define its implementation in at least one C
source file:

```c
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"
```

By default, TinyCG does not have any dependencies. This means that you need to
provide your own custom allocators (see the `TCG_Data` member
`increaseCapacity` in `TinyCG.h`). If you want to use a default allocator that
is based on `malloc`, you can define `TINYCG_USE_STDLIB` before
`TINYCG_IMPLEMENTATION`. 

# Example and explanation

## Data creation and vertex processing

First, implement the library in a source file:

```c
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"
```

You can create an abstraction to your data with your custom vertex structure by using
the function `TCG_BaseData`:

```c
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 normal;
    Vec2 uv;
} Vertex;

TCG_Data data = TCG_BaseData(
                    TCG_TRIANGLE,
                    sizeof(Vertex) / sizeof(float),
                    offsetof(Vertex, pos) / sizeof(float)
                );
```

The first argument is the polygon type that your data represents; you can directly use
numbers (2, 3, 4, 5) or use the flags such as `TCG_LINE`, `TCG_TRIANGLE` etc.

The second argument is the number of floats that your vertex structure
contains, and the third argument is the position offset from the start of the
structure in floats. 

A structure with N floats (such as our custom Vertex structure) is equivalent to an array
of N floats. So, both of the following codes are equivalent:

```c
Vertex vertex;

// this code:

Vertex *v = &vertex;
v->pos.x = 0.5f;
v->pos.y = 2.3f;
v->pos.z = 2.9f;

// is equivalent to:

float *f = &vertex;
f[0] = 0.5f;
f[1] = 2.3f;
f[2] = 2.9f;
```

That's how the library can handle arbitrary structures.

To add your data, you need also to provide a custom allocator through the
function pointer `increaseCapacity` in TCG\_Data. Although, if you have access
to libc, it is recommended that you use the default malloc-based allocator by
setting the flag `TINYCG_USE_STDLIB`.

With the allocator set, you can add your data with TCG\_AppendData:

```c
static Vertex vertices[MAX_VERTICES];
unsigned int n = get_vertices_num();

read_from_disk(vertices, n);

TCG_AppendData(&data, vertices, n);

// if you want to reset the number of vertices on data, you can just
// set data.len to 0.
```

Then, the vertex processing pipeline is quite simple:

```c
TCG_Mat4 matrices_with_projection;

TCG_ApplyTransformation(&data, matrices_with_projection);
TCG_SmartClipping(&data);
TCG_ApplyProjection(&data);
TCG_ScaleToScreenSize(&data, WINDOW_WIDTH, WINDOW_HEIGHT);
TCG_CullFaces(&data, TCG_BACKFACE); // optional
```

With this, you have all of your vertices processed to be drawn on the screen.
The x and y of each vertex are on screen coordinates and the z is in normalized
space. You can send this to any renderer such as SDL, raylib or even OpenGL.
You can also create your own custom software renderer using TinyCG. 

## Using rasterization functions

To use TinyCG's rasterization functions, you need to set the function
`putPixel` on the TCG\_Data. It takes a function that the first argument is the
`void *userdata` (that also can be set in TCG\_Data) and the second argument is
a `const void *vertex`. Here's an example of usage:

```c
void custom_putPixel(void *userdata, const void *vertex_ptr) {
    // 'pseudocode'
    Canvas *canvas = userdata;
    const Vertex *vertex = vertex_ptr;

    Color color = getColor(vertex->uv);

    if(!can_draw_depth_buffer(canvas, vertex->pos)) {
        return;
    }

    canvas_put_pixel(canvas, vertex->pos, color);
}

// ...

Canvas my_canvas;

data.putPixel = custom_putPixel;
data.userdata = &my_canvas;
```

With this set, you can call TinyCG's rasterization functions. You can render
with perspective-correct mapping or affine mapping:

```c
TCG_RenderPerspective(&data);
// or
TCG_RenderAffine(&data);
```

## Examples included

This repository contains the two following examples:
- [example.c](/example.c): Basic SDL3 example.
- [example2.c](/example2.c): Basic SDL3 example with use of the rendering
  functions.
