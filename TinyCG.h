/*
LICENSE
Copyright (c) 2026 Gabriel Martins

This software is provided 'as-is', without any express or implied warranty.
In no event will the authors be held liable for any damages arising from the
use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not claim
that you wrote the original software. If you use this software in a product,
an acknowledgment in the product documentation would be appreciated but is
not required.
2. Altered source versions must be plainly marked as such, and must not be
misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
*/

/**
@mainpage
# Introduction
TinyCG is an utility library for Computer Graphics. It is written in
C89 (ANSI C) without dependencies and distributed under the zlib license.

TinyCG is a single-header library. To use it in your project, you must do
this in at least one source file:

```
#define TINYCG_IMPLEMENTATION
#include "TinyCG.h"
```

By default, TinyCG does not have any dependencies, not even libc. This means
that you need to set up the library with your own custom allocators through
function pointers like increaseCapacity (see TCG_Data). If you define
TINYCG_USE_STDLIB before the implementation then the function pointer
increaseCapacity will be set to a default allocator that uses stdlib malloc
and realloc. With this, you can just append your data with TCG_AppendData
without providing a custom allocator.
*/

#ifndef TINYCG_H
#define TINYCG_H

#ifdef __cplusplus
extern "C" {
#endif

#define TCG_NULL (0)
#define TCG_BACKFACE 0
#define TCG_FRONTFACE 1

#define TCG_LINE 2
#define TCG_TRIANGLE 3
#define TCG_QUAD 4

typedef unsigned int TCG_Uint;
typedef float TCG_Mat4[16];
typedef float TCG_Vec3[3];

/**
 * @brief TinyCG use this structure as an abstraction to access your
 * data.
 *
 * The library works with arbitrary types of data. It interprets your vertex
 * data as an array of float values. For example:
 *
 * ```
 * typedef struct Vertex {
 *    float x, y, z;
 *    float r, g, b;
 *    float u, v;
 * };
 * ```
 *
 * Internally, this is equivalent to an array of 8 floats. So, the library
 * interpret your data as an array of *stride* floats. The library also knows
 * where the position starts through the variable position_offset. The rest of
 * the data may be interpolated (for example when clipping triangles).
 */
typedef struct TCG_Data {
	/**
	 * @brief Raw is a dynamic array of vertices with size (capacity * stride) in floats.
	 */
	float *raw;

	/**
	 * @brief w is a dynamic array with size capacity in floats.
	 */
	float *w;

	void *userdata;

	/**
    * @brief If capacity > len, a function can call increaseCapacity() to be able
    * to handle more data. The first argument is the struct that called the
    * function and the second argument is the new expected capacity.
	* Returns 0 if it fails to allocate of more data. 
    */
	int (*increaseCapacity)(struct TCG_Data *, TCG_Uint);

	/**
	 * @brief The first argument is userdata and the second argument is a pointer
	 * to the vertex data.
	 */
	void (*putPixel)(void *, const void *);

	/**
	 * @brief The number of points of the polygon that the data uses.
	 */
	TCG_Uint polygon_type;

	/**
	 * @brief The offset from the vertex start of the position vector in floats.
	 */
	TCG_Uint position_offset;

	/**
	 * @brief The number of floats that your data type has.
	 */
	TCG_Uint stride;

	/**
	 * @brief The number of vertices the data contains.
	 */
	TCG_Uint len;

	TCG_Uint capacity;
} TCG_Data;

/**
 * @defgroup vertex_functions Vertex related functions
 *
 * @{
 */

/**
 * @brief Create a data type with the specified arguments.
 *
 * By default, the non-specified members of the data are NULL or 0. If
 * TINYCG_USE_STDLIB is set, then increaseCapacity is set to a default allocator
 * based on malloc.
 *
 * @param polygon_type the number of points the polygon has. For convenience,
 * the API has flags such as TCG_LINE, TCG_TRIANGLE and TCG_QUAD.
 * @param stride the number of floats the vertex has.
 * @param position_offset the offset from the start of the position vector (x,
 * y, z) in floats.
 * @returns a TCG_Data struct set with the specified values.
 */
TCG_Data TCG_BaseData(TCG_Uint polygon_type, TCG_Uint stride, TCG_Uint position_offset);

/**
 * @brief Free the memory used by the float vector raw.
 *
 * This function can be used only if TINYCG_USE_STDLIB is defined. It frees the
 * memory allocated by the default allocator.
 *
 * @param data data.
 */
void TCG_FreeData(TCG_Data *data);

/**
 * @brief Append N points to the vertex vector in a TCG_Data.
 *
 * Copies the num_points in p to the end of the vertex vector and sets the w
 * value to 1.0f. It may increase capacity.
 *
 * The funcion will fail if it fails to increase the capacity.
 *
 * @param data data.
 * @param p an array with num_points vertices.
 * @param num_points the number of points in the array.
 * @returns 1 at success, 0 at failure.
 */
int TCG_AppendData(TCG_Data *data, const void *p, TCG_Uint num_points);

/**
 * @brief Transform the vertices in the data by using a matrix transforation.
 *
 * The matrix must be in the column-major format.
 *
 * @param data data.
 * @param m a valid matrix transformation.
 */
void TCG_Transform(const TCG_Data *data, const TCG_Mat4 m);

/**
 * @brief Reset the homogenous value w to 1.0f.
 *
 * @param data data.
 */
void TCG_ResetW(const TCG_Data *data);

/**
 * @brief Remove polygons that contains at least a point outsite the view
 * frustum.
 *
 * @param data data.
 *
 * @sa TCG_SmartClipping
 * @sa TCG_CullFaces
 */
void TCG_DumbClipping(TCG_Data *data);

/**
 * @brief Clip polygons by intersecting and splitting them with the view frustum
 * planes.
 *
 * This function only works with lines or triangles (TCG_LINE or TCG_TRIANGLE).
 * For other types of polygons, it calls TCG_DumbClipping.
 *
 * This function must be called before applying the projection with
 * TCG_ApplyProjection.
 *
 * It may increase the capacity of the vertex vector.
 *
 * @param data data.
 * @returns 1 at success, 0 at failure.
 *
 * @sa TCG_DumbClipping
 * @sa TCG_CullFaces
 */
int TCG_SmartClipping(TCG_Data *data);

/**
 * @brief Cull triangle backfaces or frontfaces.
 *
 * This function only works with triangles.
 *
 * This function can be called only after the projection was applied to the
 * vertices (TCG_ApplyProjection) and it was scaled to the screen space
 * (TCG_ScaleToScreenSize).
 *
 * @param data data.
 * @param flags flags (TCG_BACKFACE or TCG_FRONTFACE).
 *
 * @sa TCG_DumbClipping
 * @sa TCG_SmartClipping
 */
void TCG_CullFaces(TCG_Data *data, int flags);

/**
 * @brief Divide the position vector by w for all vertices.
 *
 * The (x, y, z) of all vertices will be normalized.
 *
 * @param data data.
 *
 * @sa TCG_ScaleToScreenSize
 */
void TCG_ApplyProjection(const TCG_Data *data);

/**
 * @brief Transform the normalized position vectors to screen space.
 *
 * The (x, y) coordinates of the vertices will be transformed. Z will stil be normalized.
 *
 * The convention is that (0, 0) is on the top left of the screen, so it inverts the Y-axis.
 *
 * @param data data.
 * @param w the width of the screen.
 * @param h the height of the screen.
 *
 * @sa TCG_ApplyProjection
 */
void TCG_ScaleToScreenSize(const TCG_Data *data, TCG_Uint w, TCG_Uint h);

/**
 * @brief Triangulate a mesh.
 *
 * This function will change the polygon_type to TCG_TRIANGLE afterwards.
 *
 * @param data data.
 */
void TCG_Triangulate(TCG_Data *data);

/** @} */

/**
 * @defgroup math_functions Math related functions.
 * @{
 */

/**
 * @brief Convert an angle from degrees to radians.
 *
 * @param x the angle in degrees.
 * @returns the angle in radians.
 */
float TCG_Radians(float x);

/**
 * @brief Compute a perspective matrix with the given parameters.
 *
 * @param m matrix.
 * @param fov_y vertical field of view.
 * @param ratio the width over height ratio.
 * @param near the near plane.
 * @param far the far plane.
 */
void TCG_Mat4Perspective(TCG_Mat4 m, float fov_y, float ratio, float near, float far);

/*
 * The following functions do NOT compute matrix multiplications.
 * They just copies the value to the matrix passed as an argument.
 */

/**
 * @brief Set a matrix to the identity matrix.
 *
 * @param m matrix.
 */
void TCG_Mat4Identity(TCG_Mat4 m);

/**
 * @brief Set a matrix to translation matrix.
 *
 * @param m matrix.
 * @param position position.
 */
void TCG_Mat4Translate(TCG_Mat4 m, TCG_Vec3 position);

/**
 * @brief Set a matrix to scaling matrix.
 *
 * @param m matrix.
 * @param scale scale.
 */
void TCG_Mat4Scale(TCG_Mat4 m, TCG_Vec3 scale);

/**
 * @brief Set a matrix to rotation matrix around the X axis.
 *
 * @param m matrix.
 * @param angle angle.
 */
void TCG_Mat4RotateX(TCG_Mat4 m, float angle);

/**
 * @brief Set a matrix to rotation matrix around the Y axis.
 *
 * @param m matrix.
 * @param angle angle.
 */
void TCG_Mat4RotateY(TCG_Mat4 m, float angle);

/**
 * @brief Set a matrix to rotation matrix around the Z axis.
 *
 * @param m matrix.
 * @param angle angle.
 */
void TCG_Mat4RotateZ(TCG_Mat4 m, float angle);

/*
 * The following functions are equivalent to:
 * TCG_Mat4 op, res;
 * TCG_Mat4Operation(op, ...);
 * TCG_Mat4Mul(op, res);
 */

void TCG_Mat4TranslateMul(TCG_Mat4 m, TCG_Vec3 position);
void TCG_Mat4ScaleMul(TCG_Mat4 m, TCG_Vec3 scale);
void TCG_Mat4RotateXMul(TCG_Mat4 m, float angle);
void TCG_Mat4RotateYMul(TCG_Mat4 m, float angle);
void TCG_Mat4RotateZMul(TCG_Mat4 m, float angle);

/**
 * @brief Compute the product of two matrices.
 *
 * Computes the a * b and saves the value to b.
 *
 * @param a matrix.
 * @param b matrix.
 */
void TCG_Mat4Mul(const TCG_Mat4 a, TCG_Mat4 b);

/** @} */

/**
 * @defgroup sort_functions Sorting related functions.
 * @{
 */

/**
 * @brief Compare the average depth of two polygons.
 *
 * @param data data.
 * @param p1 the start vertex index of the first polygon.
 * @param p2 the start vertex index of the second polygon.
 * @retval -1 if the average depth of the first polygon is less than the average
 * depth of the second polygon.
 * @retval 0 if the average depth of both polygons are equal.
 * @retval 1 if the average depth of the first polygon is greater than the average
 * depth of the second polygon.
 */
int TCG_ComparePolygonsDepth(const TCG_Data *data, TCG_Uint p1, TCG_Uint p2);

/**
 * @brief Sort polygons by depth.
 *
 * Intended to be used for renderization with painter's algorithm.
 * It works with any type of polygon.
 *
 * @param data data.
 * @returns 1 at success, 0 at failure.
 */
int TCG_SortByDepth(TCG_Data *data);

/**
 * @brief Verify if the polygons are sorted by depth.
 *
 * @param data data.
 * @returns 1 if the polygons are sorted by depth, 0 otherwise.
 */
int TCG_IsSortedByDepth(const TCG_Data *data);

/** @} */

/**
 * @defgroup rasterization_functions Rasterization related functions.
 * @{
 */

/**
 * @brief Render all polygons with wireframe mode.
 *
 * @param data data.
 */
void TCG_RenderWireframe(TCG_Data *data);

/**
 * @brief Render all polygons with affine texture mapping.
 *
 * @param data data.
 */
void TCG_RenderAffine(TCG_Data *data);

/**
 * @brief Render all polygons with perspective-correct texture mapping.
 *
 * @param data data.
 */
void TCG_RenderPerspective(TCG_Data *data);

/** @} */

#ifdef __cplusplus
}
#endif

#endif /* TINYCG_H */

#ifdef TINYCG_IMPLEMENTATION 

#ifdef TINYCG_USE_STDLIB
#include <stdlib.h>
#endif

#define mat4_clean(m) do{ int i; for(i = 0; i < 16; i++) m[i] = 0.0f; } while(0)
#define mat4_copy(a, b) do{ int i; for(i = 0; i < 16; i++) a[i] = b[i]; } while(0)
#define vec3_copy(res, a) do{res[0]=a[0];res[1]=a[1];res[2]=a[2];} while(0)
#define vec4_copy(res, a) do{res[0]=a[0];res[1]=a[1];res[2]=a[2];res[3]=a[3];} while(0)
#define vec4_dot(a, b) (a[0]*b[0]+a[1]*b[1]+a[2]*b[2]+a[3]*b[3])
#define vec4_sub(res, a, b) do{res[0]=a[0]-b[0];res[1]=a[1]-b[1];res[2]=a[2]-b[2];res[3]=a[3]-b[3];} while(0)

#define TCG_Swap(type, a, b) \
	do { \
		type __TMP_SWAP_VAR = a; \
		a = b; \
		b = __TMP_SWAP_VAR; \
	} while(0)

#define TCG_CLIPRES_NOCUT -2
#define TCG_CLIPRES_OUTSIDE -1
#define TCG_CLIPRES_CUT1 0
#define TCG_CLIPRES_CUT2 1

#define PI      3.1415926535f
#define HALF_PI 1.5707963267f
#define TAU     6.2831853071f

#define COS_TAYLOR_C1 0.5f
#define COS_TAYLOR_C2 0.0416666666f
#define COS_TAYLOR_C3 0.0013888889f
#define COS_TAYLOR_C4 0.0000248015f

#define COSF TCG_Cos
#define SINF TCG_Sin
#define TANF TCG_Tan

#define ABSF(a) ((a) > 0.0f ? (a) : (-(a)))
#define MAXF(a, b) ((a) > (b) ? (a) : (b))
#define MINF(a, b) ((a) < (b) ? (a) : (b))

typedef float TCG_Vec4[4];

/* vec3 reference */
typedef float * vec3r;
typedef float * vec4r;

typedef TCG_Uint uint;
typedef TCG_Vec3 vec3;
typedef TCG_Vec4 vec4;

typedef struct TCG_ClipLineRes {
	int return_state;
	float interpolation;
} TCG_ClipLineRes;

typedef struct TCG_ClipList {
	uint start;
	uint len;
} TCG_ClipList;

typedef struct TCG_ClipContext {
	TCG_Data *data;

	TCG_ClipList output_list;
	TCG_ClipList input_list;

	vec4 normal;
	uint working_index;

	int error;
} TCG_ClipContext;

typedef struct TCG_PairInt {
	uint start, end;
} TCG_PairInt;

static const vec4 frustum_planes[6] = {
	{1.0f, 0.0f, 0.0f, 1.0f},
	{0.0f, 1.0f, 0.0f, 1.0f},
	{0.0f, 0.0f, 1.0f, 1.0f},
	{-1.0f, 0.0f, 0.0f, 1.0f},
	{0.0f, -1.0f, 0.0f, 1.0f},
	{0.0f, 0.0f, -1.0f, 1.0f},
};

/* ==== PRIVATE FUNCTIONS DECLARATIONS BEGIN ==== */

/* Math functions */
static float TCG_Cos(float x);
#define TCG_Sin(x) TCG_Cos((x) - HALF_PI)
#define TCG_Tan(x) (TCG_Sin(x) / TCG_Cos(x))

/* Copying/pushing functions */
static void TCG_SwapFloatN(float *dst, float *src, uint n);
static void TCG_CopyFloatN(float *dst, const float *src, uint n);
static void TCG_SwapPointsN(const TCG_Data *output, uint out_i, const TCG_Data *input, uint in_i, uint n);
static void TCG_CopyPointsN(const TCG_Data *output, uint out_i, const TCG_Data *input, uint in_i, uint n);
static int TCG_PushPointsToOutput(TCG_Data *output, const TCG_Data *input, uint index, uint n);
static void TCG_RemovePolygon(TCG_Data *data, uint index);

/* Data manipulation */
static vec3r TCG_GetPoint(const TCG_Data *data, uint i);
static void TCG_GetVec4(const TCG_Data *data, uint i, vec4 p);
static void TCG_LerpPoints(const TCG_Data *data, uint res, uint from, uint to, float u);
static void TCG_InterpPointsPerspective(const TCG_Data *data, uint res, uint from, uint to, float u);
static void TCG_InterpPoints(const TCG_Data *data, uint res, uint from, uint to, float u, int affine);
static int TCG_IncreaseCapacity(TCG_Data *data, uint expected);

#ifdef TINYCG_USE_STDLIB
static int TCG_MallocIncreaseCapacity(TCG_Data *data, uint expected); 
#endif

/* Visibility */
static int TCG_IsPointVisible(const TCG_Data *data, uint point_index);
static int TCG_IsPolygonFullyVisible(const TCG_Data *data, uint poly_start);

/* Transforming points */
static void TCG_ApplyTransformOnPoint(const TCG_Data *data, uint point_index, const TCG_Mat4 m);
static TCG_ClipLineRes TCG_ClipLine(const vec4 p1, const vec4 p2, const vec4 normal_plane);
static void TCG_MakeTriangulation(const TCG_Data *data, uint tri_start, uint poly_start);

/* Clipping triangles */
static TCG_ClipContext TCG_CreateClipContext(TCG_Data *data, uint poly_start);
static void TCG_PushToOutputClipContext(TCG_ClipContext *ctx, uint index);
static void TCG_ClipOnClipContext(TCG_ClipContext *ctx);
static int TCG_MakeTriClipContext(TCG_ClipContext *ctx);

/* General clipping */
static uint TCG_ClipPoly2(const TCG_Data *data, uint poly_start);
static uint TCG_ClipPoly3(TCG_Data *data, uint poly_start, int *error);

static void TCG_SmartClipping2(TCG_Data *data);
static void TCG_SmartClipping3(TCG_Data *data, int *error);

/* Culling */
static int TCG_IsTriangleFrontFacing(const TCG_Data *data, uint poly_start);

/* Sorting */
static uint TCG_PartitionDepth(const TCG_Data *data, uint start, uint end);
static void TCG_QuickSortDepth(const TCG_Data *data);
static void TCG_InsertionSortDepth(const TCG_Data *data, uint start, uint end);

/* Rasterization */
static void TCG_SortPointsByY(const TCG_Data *data, uint indices[3]);
static void TCG_FloorPointCoords(const TCG_Data *data, uint index);
static void TCG_RasterizeLine(const TCG_Data *data, uint indices[2], int affine);
static void TCG_RasterizeTrianglePart(const TCG_Data *data, uint indices[3], uint start, int affine);
static void TCG_RasterizeTriangle(const TCG_Data *data, uint indices[3], int affine);
static void TCG_RasterizeAllLines(const TCG_Data *data, int affine);
static void TCG_RasterizeAllTriangles(const TCG_Data *data, int affine);
static void TCG_RasterizeAllPolygonsGeneric(const TCG_Data *data, int affine);
static void TCG_RenderFullData(TCG_Data *data, int affine);

static float TCG_Cos(float x) {
	float x2, sign = 1.0f;
	int n;

	if(x < 0.0f) x = -x;

	n = (int) (x / TAU);

	x = x - n * TAU;

	if(x > PI) x = TAU - x;

	if(x > HALF_PI) {
		x = PI - x;
		sign = -1.0f;
	}

	x2 = x * x;

	return sign * (
		1 - x2 * (
		COS_TAYLOR_C1 - x2 * (
		COS_TAYLOR_C2 - x2 * (
		COS_TAYLOR_C3 - x2 * (
		COS_TAYLOR_C4)))));
}

static void TCG_SwapFloatN(float *dst, float *src, uint n) {
	uint i;

	for(i = 0; i < n; i++) {
		TCG_Swap(float, dst[i], src[i]);
	}
}

static void TCG_CopyFloatN(float *dst, const float *src, uint n) {
	while(n-- != 0) {
		*(dst++) = *(src++);
	}
}

static void TCG_SwapPointsN(const TCG_Data *output, uint out_i, const TCG_Data *input, uint in_i, uint n) {
	TCG_SwapFloatN(
			output->raw + out_i * output->stride,
			input->raw + in_i * input->stride,
			n * input->stride
			);

	TCG_SwapFloatN(
			output->w + out_i,
			input->w + in_i,
			n
			);
}

static void TCG_CopyPointsN(const TCG_Data *output, uint out_i, const TCG_Data *input, uint in_i, uint n) {
	TCG_CopyFloatN(
			output->raw + out_i * output->stride,
			input->raw + in_i * input->stride,
			n * input->stride
			);

	TCG_CopyFloatN(
			output->w + out_i,
			input->w + in_i,
			n
			);
}

static int TCG_PushPointsToOutput(TCG_Data *output, const TCG_Data *input, uint index, uint n) {
	if(!TCG_IncreaseCapacity(output, output->len + n)) {
		return 0;
	}

	TCG_CopyPointsN(
			output,
			output->len,
			input,
			index,
			n
			);

	output->len += n;

	return 1;
}

static void TCG_RemovePolygon(TCG_Data *data, uint index) {
	uint n = data->polygon_type;

	if(index + n == data->len) {
		data->len -= n;
		return;
	}

	TCG_CopyPointsN(
			data,
			index,
			data,
			data->len - n,
			n
			);

	data->len -= n;
}

static vec3r TCG_GetPoint(const TCG_Data *data, uint i) {
	return (vec3r) (
			data->raw + i * data->stride + data->position_offset
			);
}

static void TCG_GetVec4(const TCG_Data *data, uint i, vec4 p) {
	vec3r v3 = TCG_GetPoint(data, i);

	vec3_copy(p, v3);
	p[3] = data->w[i];
}

static void TCG_LerpPoints(const TCG_Data *data, uint res, uint from, uint to, float u) {
	uint i;

	data->w[res] = data->w[from] * (1.0f - u) + data->w[to] * u;

	res *= data->stride;
	from *= data->stride;
	to *= data->stride;

	for(i = 0; i < data->stride; i++) {
		data->raw[res + i] = 
			data->raw[from + i] * (1.0f - u) + 
			data->raw[to + i] * u;
	}
}

static void TCG_InterpPointsPerspective(const TCG_Data *data, uint res, uint from, uint to, float u) {
	uint i;

	float inv_wfrom = 1.0f / data->w[from];
	float inv_wto = 1.0f / data->w[to];
	float inv_wlerp = inv_wfrom * (1.0f - u) + inv_wto * u;

	data->w[res] = 1.0f / inv_wlerp;

	res *= data->stride;
	from *= data->stride;
	to *= data->stride;

	for(i = 0; i < 3; i++) {
		data->raw[res + i + data->position_offset] = 
			data->raw[from + i + data->position_offset] * (1.0f - u) + 
			data->raw[to + i + data->position_offset] * u;
	}

	for(i = 0; i < data->stride; i++) {
		if(i == data->position_offset) {
			i += 2;
			continue;
		}

		data->raw[res + i] = (
				data->raw[from + i] * inv_wfrom * (1.0f - u) + 
				data->raw[to + i] * inv_wto * u
				) / inv_wlerp;
	}
}

static void TCG_InterpPoints(const TCG_Data *data, uint res, uint from, uint to, float u, int affine) {
	if(affine) {
		TCG_LerpPoints(data, res, from, to, u);
	} else {
		TCG_InterpPointsPerspective(data, res, from, to, u);
	}
}

static int TCG_IncreaseCapacity(TCG_Data *data, uint expected) {
	if(expected < data->capacity) {
		return 1;
	}

	if(data->increaseCapacity == TCG_NULL) return 0;

	return data->increaseCapacity(data, expected);
}

#ifdef TINYCG_USE_STDLIB
static int TCG_MallocIncreaseCapacity(TCG_Data *data, uint expected) {
	uint better_expected = data->capacity * 2;
	float *new_raw, *new_w;

	if(expected < better_expected) {
		expected = better_expected;
	}

	new_raw = (float *) realloc(
			data->raw,
			expected * data->stride * sizeof(float)
			);

	if(new_raw == NULL) {
		return 0;
	}

	data->raw = new_raw;

	new_w = (float *) realloc(
			data->w,
			expected * sizeof(float)
			);

	if(new_w == NULL) {
		return 0;
	}

	data->w = new_w;

	data->capacity = expected;

	return 1;
}
#endif

static int TCG_IsPointVisible(const TCG_Data *data, uint point_index) {
	vec3r point;
	float w;

	point = TCG_GetPoint(data, point_index);
	w = data->w[point_index];

	if(point[0] > w || point[0] < -w) return 0;
	if(point[1] > w || point[1] < -w) return 0;
	if(point[2] > w || point[2] < -w) return 0;

	return 1;
}

static int TCG_IsPolygonFullyVisible(const TCG_Data *data, uint poly_start) {
	uint i, n;

	n = data->polygon_type;

	for(i = 0; i < n; i++) {
		if(!TCG_IsPointVisible(data, poly_start + i)) {
			return 0;
		}
	}

	return 1;
}

static void TCG_ApplyTransformOnPoint(const TCG_Data *data, uint point_index, const TCG_Mat4 m) {
	vec3r point = TCG_GetPoint(data, point_index);
	float w = data->w[point_index];
	float res[4];
	int i;

	for(i = 0; i < 4; i++) {
		res[i] = 
			m[i+0]  * point[0] +
			m[i+4]  * point[1] +
			m[i+8]  * point[2] +
			m[i+12] * w;
	}

	vec3_copy(point, res);
	data->w[point_index] = res[3];
}

static TCG_ClipLineRes TCG_ClipLine(const vec4 p1, const vec4 p2, const vec4 normal_plane) {
	float d1, d2;
	vec4 diff;
	TCG_ClipLineRes pair;

	pair.interpolation = 0.0f;

	d1 = vec4_dot(p1, normal_plane);
	d2 = vec4_dot(p2, normal_plane);

	vec4_sub(diff, p2, p1);

	if(d1 >= 0.0f && d2 >= 0.0f) {
		pair.return_state = TCG_CLIPRES_NOCUT;
		return pair;
	}

	if(d1 < 0.0f && d2 < 0.0f) {
		pair.return_state = TCG_CLIPRES_OUTSIDE;
		return pair;
	}

	pair.interpolation = -vec4_dot(normal_plane, p1) / vec4_dot(normal_plane, diff);

	if(d1 < 0.0f) {
		pair.return_state = TCG_CLIPRES_CUT1;
	}

	if(d2 < 0.0f) {
		pair.return_state = TCG_CLIPRES_CUT2;
	}

	return pair;
}

static void TCG_MakeTriangulation(const TCG_Data *data, uint tri_start, uint poly_start) {
	uint i;
	uint n = data->polygon_type;

	for(i = 1; i < n - 1; i++) {
		TCG_CopyPointsN(data, tri_start++, data, poly_start, 1);
		TCG_CopyPointsN(data, tri_start++, data, poly_start + i, 1);
		TCG_CopyPointsN(data, tri_start++, data, poly_start + i + 1, 1);
	}
}

static TCG_ClipContext TCG_CreateClipContext(TCG_Data *data, uint poly_start) {
	TCG_ClipContext ctx;
	uint stack_size = 40;
	uint sp;
	ctx.error = 0;

	if(!TCG_IncreaseCapacity(data, data->len + stack_size)) {
		ctx.error = 1;
		return ctx;
	}

	sp = data->capacity;

	ctx.data = data;

	ctx.working_index = --sp;

	sp -= 9;
	ctx.input_list.len = 0;
	ctx.input_list.start = sp;

	sp -= 9;
	ctx.output_list.len = 3;
	ctx.output_list.start = sp;

	TCG_CopyPointsN(
			data,
			ctx.output_list.start,
			data,
			poly_start,
			3
			);

	return ctx;
}

static void TCG_PushToOutputClipContext(TCG_ClipContext *ctx, uint index) {
	TCG_CopyPointsN(
			ctx->data,
			ctx->output_list.start + ctx->output_list.len++,
			ctx->data,
			index,
			1
			);
}

static void TCG_ClipOnClipContext(TCG_ClipContext *ctx) {
	uint i;
	uint prev_index, curr_index;
	vec4 prev_point, curr_point;
	TCG_ClipLineRes res;

	for(i = 0; i < ctx->input_list.len; i++) {
		curr_index = ctx->input_list.start + i;
		prev_index = curr_index - 1;
		if(i == 0) prev_index += ctx->input_list.len;

		TCG_GetVec4(ctx->data, prev_index, prev_point);
		TCG_GetVec4(ctx->data, curr_index, curr_point);

		res = TCG_ClipLine(prev_point, curr_point, ctx->normal);

		TCG_LerpPoints(ctx->data, ctx->working_index, prev_index, curr_index, res.interpolation);

		switch(res.return_state) {
			case TCG_CLIPRES_OUTSIDE:
				break;

			case TCG_CLIPRES_CUT1:
				TCG_PushToOutputClipContext(ctx, ctx->working_index);
				/* fallthrough */
			case TCG_CLIPRES_NOCUT:
				TCG_PushToOutputClipContext(ctx, curr_index);
				break;

			case TCG_CLIPRES_CUT2:
				TCG_PushToOutputClipContext(ctx, ctx->working_index);
				break;
		}
	}
}

static int TCG_MakeTriClipContext(TCG_ClipContext *ctx) {
	uint i = 0;
	int success;
	uint s;

	s = ctx->output_list.start;

	if(ctx->output_list.len == 0) {
		return 1;
	}

	for(i = 1; i < ctx->output_list.len - 1; i++) {
		success = TCG_PushPointsToOutput(
				ctx->data,
				ctx->data,
				s,
				1
				);

		if(!success) return 0;

		success = TCG_PushPointsToOutput(
				ctx->data,
				ctx->data,
				s + i,
				2
				);

		if(!success) return 0;
	}

	return 1;
}

static uint TCG_ClipPoly2(const TCG_Data *data, uint poly_start) {
	vec4 p1, p2;
	uint i;
	TCG_ClipLineRes res;

	for(i = 0; i < 6; i++) {
		TCG_GetVec4(data, poly_start, p1);
		TCG_GetVec4(data, poly_start + 1, p2);

		res = TCG_ClipLine(p1, p2, frustum_planes[i]);

		if(res.return_state == TCG_CLIPRES_OUTSIDE) {
			return 0;
		} else if(res.return_state == TCG_CLIPRES_NOCUT) {
			continue;
		}

		TCG_LerpPoints(
				data,
				poly_start + res.return_state,
				poly_start,
				poly_start + 1,
				res.interpolation
				);
	}

	return 2;
}

static uint TCG_ClipPoly3(TCG_Data *data, uint poly_start, int *error) {
	TCG_ClipContext ctx;
	uint i;

	ctx = TCG_CreateClipContext(data, poly_start);

	if(ctx.error) {
		*error = 1;
		return 0;
	}

	for(i = 0; i < 6; i++) {
		vec4_copy(ctx.normal, frustum_planes[i]);
		TCG_Swap(TCG_ClipList, ctx.input_list, ctx.output_list);
		ctx.output_list.len = 0;

		TCG_ClipOnClipContext(&ctx);

		if(ctx.output_list.len == 0) return 0;
	}

	if(!TCG_MakeTriClipContext(&ctx)) {
		*error = 1;
		return 0;
	}

	return (ctx.output_list.len - 2) * 3;
}

static void TCG_SmartClipping2(TCG_Data *data) {
	uint i = 0, n = data->polygon_type;

	while(i < data->len) {
		uint added;

		added = TCG_ClipPoly2(data, i);

		if(added > 0) {
			i += n;
			continue;
		}

		TCG_RemovePolygon(data, i);
	}
}

static void TCG_SmartClipping3(TCG_Data *data, int *error) {
	uint i = 0, n = data->polygon_type, clipped = 0;

	while(i < data->len - clipped) {
		if(TCG_IsPolygonFullyVisible(data, i)) {
			i += n;
			continue;
		}

		clipped += TCG_ClipPoly3(data, i, error);

		if(*error) {
			break;
		}

		TCG_RemovePolygon(data, i);

		if(clipped > 0) {
			clipped -= n;
			i += n;
		}
	}
}

static int TCG_IsTriangleFrontFacing(const TCG_Data *data, uint poly_start) {
	vec3r p0, p1, p2;
	float area;

	p0 = TCG_GetPoint(data, poly_start+0);
	p1 = TCG_GetPoint(data, poly_start+1);
	p2 = TCG_GetPoint(data, poly_start+2);

	area = (p1[0] - p0[0]) * (p2[1] - p0[1]) - (p2[0] - p0[0]) * (p1[1] - p0[1]);

	return area < 0.0f;
}

static uint TCG_PartitionDepth(const TCG_Data *data, uint start, uint end) {
	uint working_index, i, j, n, pivot_index;

	n = data->polygon_type;
	working_index = data->capacity - n;
	pivot_index = end;

	i = start;
	j = end;

	TCG_CopyPointsN(data, working_index, data, pivot_index, n);

	while(i < j) {
		while(TCG_ComparePolygonsDepth(data, i, working_index) < 0) {
			i += n;
		}

		while(TCG_ComparePolygonsDepth(data, j, working_index) > 0) {
			j -= n;
		}

		if(i >= j) break;

		TCG_SwapPointsN(data, i, data, j, n);

		if(j > start) j -= n;
	}

	return j;
}

static void TCG_QuickSortDepth(const TCG_Data *data) {
	TCG_PairInt pairs[32];
	uint stack_size = 1, n = data->polygon_type;

	pairs[0].start = 0;
	pairs[0].end = data->len - n;

	while(stack_size > 0) {
		TCG_PairInt pair = pairs[--stack_size];

		while(pair.end - pair.start > 17 * n) {
			uint p = TCG_PartitionDepth(data, pair.start, pair.end);
			uint left_size, right_size;

			if(p <= pair.start) {
				pair.start += n;
				continue;
			}

			if(p >= pair.end) {
				pair.end -= n;
				continue;
			}

			left_size = (p - pair.start);
			right_size = pair.end - (p + n);

			if(left_size > right_size) {
				pairs[stack_size].start = pair.start;
				pairs[stack_size].end = p;
				pair.start = p + n;
			} else {
				pairs[stack_size].start = p + n;
				pairs[stack_size].end = pair.end;
				pair.end = p;
			}

			stack_size++;
		}

		TCG_InsertionSortDepth(data, pair.start, pair.end);
	}
}

static void TCG_InsertionSortDepth(const TCG_Data *data, uint start, uint end) {
	uint working_index = 0;
	uint i, n;

	n = data->polygon_type;
	working_index = data->capacity - n;

	for(i = start + n; i <= end; i += n) {
		int j;

		TCG_CopyPointsN(data, working_index, data, i, n);
		j = (int) i - (int) n;

		while((j >= 0) && TCG_ComparePolygonsDepth(data, working_index, j) < 0) {
			TCG_CopyPointsN(data, j + n, data, j, n);
			j -= n;
		}

		TCG_CopyPointsN(data, j + n, data, working_index, n);
	}
}

static void TCG_SortPointsByY(const TCG_Data *data, uint indices[3]) {
	if(TCG_GetPoint(data, indices[0])[1] > TCG_GetPoint(data, indices[1])[1]) {
		TCG_Swap(uint, indices[0], indices[1]);
	}

	if(TCG_GetPoint(data, indices[1])[1] > TCG_GetPoint(data, indices[2])[1]) {
		TCG_Swap(uint, indices[1], indices[2]);
	}

	if(TCG_GetPoint(data, indices[0])[1] > TCG_GetPoint(data, indices[1])[1]) {
		TCG_Swap(uint, indices[0], indices[1]);
	}
}

static void TCG_FloorPointCoords(const TCG_Data *data, uint index) {
	vec3r ref = TCG_GetPoint(data, index);

	ref[0] = (int) ref[0];
	ref[1] = (int) ref[1];
}

static void TCG_RasterizeLine(const TCG_Data *data, uint indices[2], int affine) {
	vec3r p0 = TCG_GetPoint(data, indices[0]);
	vec3r p1 = TCG_GetPoint(data, indices[1]);
	int dx = p0[0] - p1[0];
	int dy = p0[1] - p1[1];
	int i, d;
	uint working_index = data->capacity - 1;

	dx = ABSF(dx);
	dy = ABSF(dy);

	if(dx > dy) d = dx;
	else d = dy;

	d = d + 1;

	for(i = 0; i < d; i++) {
		TCG_InterpPoints(
				data,
				working_index,
				indices[0],
				indices[1],
				(float) i / d,
				affine
				);

		TCG_FloorPointCoords(data, working_index);

		data->putPixel(
				data->userdata,
				data->raw + working_index * data->stride
				);
	}
}

static void TCG_RasterizeTrianglePart(const TCG_Data *data, uint indices[3], uint start, int affine) {
	int i;
	uint left_edge = data->capacity - 3; /* p0 -> p1 */
	uint right_edge = data->capacity - 2; /* p0 -> p2 */
	uint lerp_point = data->capacity - 1;
	int p[3];

	for(i = 0; i < 3; i++) {
		p[i] = TCG_GetPoint(data, indices[i])[1];
	}

	if(p[0] == p[2]) return;

	if(p[start] == p[start + 1]) return;

	for(i = p[start]; i < p[start + 1]; i++) {
		int dx;
		int j;

		TCG_InterpPoints(
				data,
				left_edge,
				indices[start], indices[start + 1],
				(float) (i - p[start]) / (p[start + 1] - p[start]),
				affine
				);

		TCG_InterpPoints(
				data,
				right_edge,
				indices[0], indices[2],
				(float) (i - p[0]) / (p[2] - p[0]),
				affine
				);

		TCG_FloorPointCoords(data, left_edge);
		TCG_FloorPointCoords(data, right_edge);

		dx = TCG_GetPoint(data, left_edge)[0] - TCG_GetPoint(data, right_edge)[0];
		dx = ABSF(dx) + 1;

		for(j = 0; j <= dx; j++) {
			TCG_InterpPoints(
					data,
					lerp_point,
					left_edge,
					right_edge,
					(float) j / dx,
					affine
					);

			TCG_GetPoint(data, lerp_point)[1] = i;
			TCG_FloorPointCoords(data, lerp_point);

			data->putPixel(
					data->userdata,
					data->raw + lerp_point * data->stride
					);
		}
	}
}

static void TCG_RasterizeTriangle(const TCG_Data *data, uint indices[3], int affine) {
	TCG_SortPointsByY(data, indices);
	TCG_RasterizeTrianglePart(data, indices, 0, affine);
	TCG_RasterizeTrianglePart(data, indices, 1, affine);
}

static void TCG_RasterizeAllLines(const TCG_Data *data, int affine) {
	uint i;
	uint indices[2];

	for(i = 0; i < data->len; i += 2) {
		indices[0] = i;
		indices[1] = i + 1;

		TCG_RasterizeLine(data, indices, affine);
	}
}

static void TCG_RasterizeAllTriangles(const TCG_Data *data, int affine) {
	uint i;
	uint indices[3];

	for(i = 0; i < data->len; i += 3) {
		indices[0] = i;
		indices[1] = i + 1;
		indices[2] = i + 2;
		
		TCG_RasterizeTriangle(
				data,
				indices,
				affine
				);
	}
}

static void TCG_RasterizeAllPolygonsGeneric(const TCG_Data *data, int affine) {
	uint i, j;
	uint n = data->polygon_type;
	uint indices[3];

	for(i = 0; i < data->len; i += n) {
		for(j = 1; j < n - 1; j++) {
			indices[0] = i;
			indices[1] = i + j;
			indices[2] = i + j + 1;

			TCG_RasterizeTriangle(data, indices, affine);
		}
	}
}

static void TCG_RenderFullData(TCG_Data *data, int affine) {
	if(data->putPixel == TCG_NULL) {
		return;
	}

	if(!TCG_IncreaseCapacity(data, data->len + 3)) {
		return;
	}

	switch(data->polygon_type) {
		case TCG_LINE:
			TCG_RasterizeAllLines(data, affine);
			break;

		case TCG_TRIANGLE:
			TCG_RasterizeAllTriangles(data, affine);
			break;

		default:
			TCG_RasterizeAllPolygonsGeneric(data, affine);
			break;
	}
}

TCG_Data TCG_BaseData(TCG_Uint polygon_type, TCG_Uint stride, TCG_Uint position_offset) {
	TCG_Data data;

	data.raw = TCG_NULL;
	data.w = TCG_NULL;
	data.userdata = TCG_NULL;
	data.increaseCapacity = TCG_NULL;
	data.putPixel = TCG_NULL;

#ifdef TINYCG_USE_STDLIB
	data.increaseCapacity = TCG_MallocIncreaseCapacity;
#endif

	data.len = 0;
	data.capacity = 0;
	data.stride = stride;
	data.position_offset = position_offset;
	data.polygon_type = polygon_type;

	return data;
}

#ifdef TINYCG_USE_STDLIB
void TCG_FreeData(TCG_Data *data) {
	if(data->raw != TCG_NULL) free(data->raw);
	if(data->w != TCG_NULL) free(data->w);

	data->raw = TCG_NULL;
	data->w = TCG_NULL;

	data->len = 0;
	data->capacity = 0;
}
#endif

int TCG_AppendData(TCG_Data *data, const void *p, TCG_Uint num_points) {
	uint i;

	if(!TCG_IncreaseCapacity(data, data->len + num_points)) {
		return 0;
	}

	TCG_CopyFloatN(
			data->raw + data->len * data->stride,
			(const float *) p,
			num_points * data->stride
			);

	for(i = 0; i < num_points; i++) {
		data->w[data->len + i] = 1.0f;
	}

	data->len += num_points;

	return 1;
}

void TCG_ResetW(const TCG_Data *data) {
	uint i;

	for(i = 0; i < data->len; i++) {
		data->w[i] = 1.0f;
	}
}

void TCG_Transform(const TCG_Data *data, const TCG_Mat4 m) {
	uint i;

	for(i = 0; i < data->len; i++) {
		TCG_ApplyTransformOnPoint(data, i, m);
	}
}

void TCG_DumbClipping(TCG_Data *data) {
	uint i = 0, n = data->polygon_type;
	
	while(i < data->len) {
		if(TCG_IsPolygonFullyVisible(data, i)) {
			i += n;
			continue;
		}

		TCG_RemovePolygon(data, i);
	}
}

int TCG_SmartClipping(TCG_Data *data) {
	int error = 0;

	switch(data->polygon_type) {
		default:
			TCG_DumbClipping(data);
			break;

		case 2:
			TCG_SmartClipping2(data);
			break;

		case 3:
			TCG_SmartClipping3(data, &error);
			break;
	}

	return error;
}

void TCG_CullFaces(TCG_Data *data, int flags) {
	uint i = 0;

	if(data->polygon_type != 3) return;

	while(i < data->len) {
		if(TCG_IsTriangleFrontFacing(data, i) != flags) {
			i += 3;
			continue;
		}

		TCG_RemovePolygon(data, i);
	}
}

void TCG_ApplyProjection(const TCG_Data *data) {
	uint i;

	for(i = 0; i < data->len; i++) {
		vec3r p = TCG_GetPoint(data, i);
		float w = data->w[i];

		if(w == 0.0f) w = 1e-6f;

		p[0] /= w;
		p[1] /= w;
		p[2] /= w;
	}
}

void TCG_ScaleToScreenSize(const TCG_Data *data, TCG_Uint w, TCG_Uint h) {
	uint i;

	for(i = 0; i < data->len; i++) {
		vec3r p = TCG_GetPoint(data, i);

		p[0] *= w;
		p[0] += w;
		p[0] /= 2;
		p[0] = (int) p[0];

		p[1] *= -1.0f;
		p[1] *= h;
		p[1] += h;
		p[1] /= 2;
		p[1] = (int) p[1];

		if(p[0] < 0.0f) p[0] = 0.0f;
		if(p[1] < 0.0f) p[1] = 0.0f;

		if(p[0] >= w - 0.1f) p[0] = w - 1.0f;
		if(p[1] >= h - 0.1f) p[1] = h - 1.0f;
	}
}

void TCG_Triangulate(TCG_Data *data) {
	uint n = data->polygon_type;
	uint poly_vertices = (n - 2) * 3;
	uint new_len = (data->len / n) * poly_vertices;
	uint new_capacity = new_len + n;
	uint working_index;
	uint i;
	uint end;

	if(data->polygon_type <= 3) return;

	if(!TCG_IncreaseCapacity(data, new_capacity)) {
		return;
	}

	working_index = data->capacity - n;
	i = data->len - n;
	end = new_len - poly_vertices;

	while(1) {
		TCG_CopyPointsN(
				data,
				working_index,
				data,
				i,
				n
				);

		TCG_MakeTriangulation(data, end, working_index);

		if(i == 0) break;
		i -= n;
		end -= poly_vertices;
	}

	data->len = new_len;
	data->polygon_type = TCG_TRIANGLE;
}

float TCG_Radians(float x) {
	return (x / 360.0f) * TAU;
}

void TCG_Mat4Perspective(TCG_Mat4 m, float fov_y, float ratio, float near, float far) {
	float f;

	mat4_clean(m);

	f = 1.0f / TANF(fov_y / 2);

	m[0] = f / ratio;
	m[5] = f;
	m[10] = (far + near) / (near - far);
	m[11] = -1.0f;
	m[14] = (2.0f * far * near) / (near - far);
}

void TCG_Mat4Identity(TCG_Mat4 m) {
	int i;

	for(i = 0; i < 16; i++) m[i] = 0.0f;

	m[0] = m[5] = m[10] = m[15] = 1.0f;
}

void TCG_Mat4Translate(TCG_Mat4 m, TCG_Vec3 position) {
	mat4_clean(m);

	m[0] = m[5] = m[10] = m[15] = 1.0f;

	vec3_copy((m + 12), position);
}

void TCG_Mat4Scale(TCG_Mat4 m, TCG_Vec3 scale) {
	mat4_clean(m);
	m[15] = 1.0f;

	m[0]  = scale[0];
	m[5]  = scale[1];
	m[10] = scale[2];
}

void TCG_Mat4RotateX(TCG_Mat4 m, float angle) {
	float cos_ang, sin_ang;

	cos_ang = COSF(angle);
	sin_ang = SINF(angle);

	mat4_clean(m);

	m[0] = 1.0f;
	m[5] = cos_ang;
	m[6] = sin_ang;
	m[9] = -sin_ang;
	m[10] = cos_ang;
	m[15] = 1.0f;
}

void TCG_Mat4RotateY(TCG_Mat4 m, float angle) {
	float cos_ang, sin_ang;

	cos_ang = COSF(angle);
	sin_ang = SINF(angle);

	mat4_clean(m);

	m[0] = cos_ang;
	m[2] = -sin_ang;
	m[5] = 1.0f;
	m[8] = sin_ang;
	m[10] = cos_ang;
	m[15] = 1.0f;
}

void TCG_Mat4RotateZ(TCG_Mat4 m, float angle) {
	float cos_ang, sin_ang;

	cos_ang = COSF(angle);
	sin_ang = SINF(angle);

	mat4_clean(m);

	m[0] = cos_ang;
	m[1] = sin_ang;
	m[4] = -sin_ang;
	m[5] = cos_ang;
	m[10] = 1.0f;
	m[15] = 1.0f;
}

void TCG_Mat4TranslateMul(TCG_Mat4 m, TCG_Vec3 position) {
	TCG_Mat4 op;
	TCG_Mat4Translate(op, position);
	TCG_Mat4Mul(op, m);
}

void TCG_Mat4ScaleMul(TCG_Mat4 m, TCG_Vec3 scale) {
	TCG_Mat4 op;
	TCG_Mat4Scale(op, scale);
	TCG_Mat4Mul(op, m);
}

void TCG_Mat4RotateXMul(TCG_Mat4 m, float angle) {
	TCG_Mat4 op;
	TCG_Mat4RotateX(op, angle);
	TCG_Mat4Mul(op, m);
}

void TCG_Mat4RotateYMul(TCG_Mat4 m, float angle) {
	TCG_Mat4 op;
	TCG_Mat4RotateY(op, angle);
	TCG_Mat4Mul(op, m);
}

void TCG_Mat4RotateZMul(TCG_Mat4 m, float angle) {
	TCG_Mat4 op;
	TCG_Mat4RotateZ(op, angle);
	TCG_Mat4Mul(op, m);
}

void TCG_Mat4Mul(const TCG_Mat4 a, TCG_Mat4 b) {
	int i, j;
	TCG_Mat4 aux;

	mat4_copy(aux, b);

	for(i = 0; i < 16; i++) {
		b[i] = 0.0f;

		for(j = 0; j < 4; j++) {
			b[i] += a[j * 4 + (i % 4)] * aux[j + (i / 4) * 4];
		}
	}
}

int TCG_ComparePolygonsDepth(const TCG_Data *data, TCG_Uint p1, TCG_Uint p2) {
	uint i, n = data->polygon_type;
	float average_p1 = 0.0f, average_p2 = 0.0f;

	for(i = 0; i < n; i++) {
		average_p1 += -TCG_GetPoint(data, p1 + i)[2];
		average_p2 += -TCG_GetPoint(data, p2 + i)[2];
	}

	average_p1 /= n;
	average_p2 /= n;

	if(average_p1 > average_p2) return 1;
	if(average_p1 < average_p2) return -1;

	return 0;
}

int TCG_SortByDepth(TCG_Data *data) {
	uint n = data->polygon_type;

	if(data->len < n) return 0;

	if(!TCG_IncreaseCapacity(data, data->len + n)) {
		return 0;
	}

	TCG_QuickSortDepth(data);

	return 1;
}

int TCG_IsSortedByDepth(const TCG_Data *data) {
	uint i;
	uint n = data->polygon_type;

	if(data->len <= n) return 1;

	for(i = 0; i < data->len - n; i += n) {
		if(TCG_ComparePolygonsDepth(data, i, i + n) > 0) {
			return 0;
		}
	}

	return 1;
}

void TCG_RenderWireframe(TCG_Data *data) {
	uint i, j;
	uint n = data->polygon_type;
	uint indices[2];

	if(data->putPixel == TCG_NULL) {
		return;
	}

	if(!TCG_IncreaseCapacity(data, data->len + 1)) {
		return;
	}

	for(i = 0; i < data->len; i += n) {
		for(j = 0; j < n; j++) {
			indices[0] = i + j;
			indices[1] = i + (j + 1) % n;

			TCG_RasterizeLine(data, indices, 1);
		}
	}
}

void TCG_RenderAffine(TCG_Data *data) {
	int is_affine = 1;
	
	TCG_RenderFullData(data, is_affine);
}

void TCG_RenderPerspective(TCG_Data *data) {
	int is_affine = 0;

	TCG_RenderFullData(data, is_affine);
}

#endif /* TINYCG_IMPLEMENTATION */
