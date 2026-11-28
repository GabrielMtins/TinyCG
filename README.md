# TinyCG

TinyCG is a utility single header library for Computer Graphics. It is written
in C89 (ANSI C) with no dependencies (not even C standard library) and is
distributed under the zlib license. This library supports arbitrary vertex
structs through an abstraction called TCG\_Data. See the [example section
below](#data-creation-and-vertex-processing).

![Cube rendered with TinyCG](screenshots/cube.png)
A cube rendered with TinyCG (see the source code [here](example2.c)).

# Features

- Works with any vertex structure made of floats.
- Clipping polygons against the view frustum.
- Face culling.
- Basic matrix transformations.
- Sorting polygons by average depth.
- Triangulation of convex polygons into `TCG_TRIANGLE` primitives.
- Polygon rasterization with affine or perspective-correct texture mapping.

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

# Building

Since TinyCG is single-header, you just include it in your project and set its
implementation through the flag `TINYCG_IMPLEMENTATION`.

You can build both examples with the following commands:
```sh
$ cc example.c -o example -lSDL3
$ cc example2.c -o example2 -lSDL3
```

# Requirements

TinyCG is written in plain ANSI C (C89). It also compiles with `-std='c99'`,
`-std='c11'`, `-std='c17'` and `-std='c23'` It was tested with GCC and Clang
with the flags `-Wall -Wextra -pedantic` and it compiles without errors or
warnings.

# Examples 

This repository contains the two following examples:
- [example.c](/example.c): Basic SDL3 example.
- [example2.c](/example2.c): Basic SDL3 example with use of the rendering
  functions.

## Minimal example

```c
#define TINYCG_USE_STDLIB
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"
#include <stddef.h>

#include "my-renderer.h"

typedef struct {
    float x, y, z;
    float r, g, b;
    float u, v;
} Vertex;

int main(void) {
    TCG_Data data;
    TCG_Mat4 projection;
    Vertex *vertices;
    unsigned int num_vertices;

    read_from_disk(&vertices, &num_vertices);

    data = TCG_BaseData(
                    TCG_TRIANGLE,
                    sizeof(Vertex) / sizeof(float),
                    0 /* pos offset = 0 floats */
                    );

    TCG_AppendData(&data, vertices, num_vertices);

    /* library function to compute the perspective projection matrix */
    TCG_Mat4Perspective(projection, TCG_Radians(45.0f), SCREEN_RATIO, 0.1f, 100.0f);

    TCG_Transform(&data, projection);
    TCG_SmartClipping(&data);
    TCG_ApplyProjection(&data);
    TCG_ScaleToScreenSize(&data, SCREEN_WIDTH, SCREEN_HEIGHT);
    TCG_CullFaces(&data, TCG_BACKFACE);

    custom_renderer_render_triangles(data->raw, data->len);

    TCG_FreeData(&data);

    return 0;
}

```

## Data creation and vertex processing

First, implement the library in a source file:

```c
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"
```

You can create an abstraction to your data with your custom vertex structure by using
the function `TCG_BaseData`:

```c
#include <stddef.h>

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

The first argument is the polygon type that your data represents; you can
directly use numbers (2, 3, 4) or use the flags such as `TCG_LINE`,
`TCG_TRIANGLE`, `TCG_QUAD` etc.

The second argument is the number of floats that your vertex structure
contains, and the third argument is the position offset from the start of the
structure in floats. 

To add your data, you also need to provide a custom allocator through the
function pointer `increaseCapacity` in TCG\_Data. This allocator manages memory
for the `raw` and `w` members of a TCG\_Data. `raw` is a vector of your custom
vertex type, so its size in bytes must be `sizeof(Vertex) * data->capacity`.
`w` is a vector of floats that represents the homogenous coordinate of a vec4,
it is used to do matrix computations in 3d space, so its size in bytes must be
`sizeof(float) * data->capacity`. 

```c
// minimal example with no error handling
int my_custom_alloc(TCG_Data *data, unsigned int new_capacity) {
    data->raw = realloc(data->raw, new_capacity * sizeof(Vertex));
    data->w = realloc(data->w, new_capacity * sizeof(float));
    data->capacity = new_capacity;
    return 1;
}

// ...

TCG_Data data;

// set up data...

data.increaseCapacity = my_custom_alloc;
```

If you have access to libc, you can instead use the default malloc-based
allocator by setting the flag `TINYCG_USE_STDLIB`:

```c
#define TINYCG_USE_STDLIB
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"

// ...

TCG_Data data = TCG_BaseData(/* ... */);

// data.increaseCapacity is already set up to a default allocator
```

With the allocator set, you can add your data with TCG\_AppendData:

```c
// pseudocode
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

set_up_matrix(matrices_with_projection);

TCG_Transform(&data, matrices_with_projection);

/* TCG_SmartClipping clips the polygons with the view frustum. TCG_DumbClipping
discards any polygons that contains at least a point outside the view frustum.
*/
TCG_SmartClipping(&data);

TCG_ApplyProjection(&data);
TCG_ScaleToScreenSize(&data, WINDOW_WIDTH, WINDOW_HEIGHT);
TCG_CullFaces(&data, TCG_BACKFACE); // optional
```

With this, you have all of your vertices processed to be drawn on the screen.
The x and y of each vertex are in screen coordinates and the z is in normalized
space. You can pass this to any renderer such as SDL, raylib or even OpenGL.
You can also create your own custom software renderer using TinyCG. 

After TCG_ScaleToScreenSize is applied, the \(0, 0\) is at the top left of the
screen. The normalized coordinates have ranges \[-1, 1\]. Winding and
face-culling convention is the same as OpenGL.

Remember to clean your data afterwards. If you have used `TCG_USE_STDLIB`, call
`TCG_FreeData(&data)` at the end of the code. If you have not used the standard
allocator, free the `data->raw` and `data->w` manually.

## Using rasterization functions

To use TinyCG's rasterization functions, you need to set the function
`putPixel` on the TCG\_Data. It takes a function that the first argument is the
`void *userdata` (that also can be set in TCG\_Data) and the second argument is
a `const void *vertex_ptr`, which you should cast back to your own vertex
struct. Here's an example of usage:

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

## Data model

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

# Flags

TinyCG has the following flags:

- `TINYCG_IMPLEMENTATION`: implements TinyCG in a C source file. Only use this
  in one source file, before including TinyCG.h.
- `TINYCG_USE_STDLIB`: sets TinyCG to use a default allocator based on malloc
  and realloc. This flag must be set in the same file that TinyCG is
  implemented.

# API reference

You can read the API reference [here](docs/API.md).

# License

TinyCG is distributed under the [zlib license](LICENSE).
