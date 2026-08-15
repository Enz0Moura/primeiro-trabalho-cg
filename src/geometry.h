#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <GL/glut.h>


typedef struct {
    float r;
    float g;
    float b;
} Color;

typedef struct {
    Color* (*create)(float r, float g, float b);
} _ColorFabric;

Color* create_color(float r, float g, float b);

typedef struct Geometry Geometry;

struct Geometry{
    void (*draw)(Geometry *self);
    Geometry* (*set_color)(Geometry *self, Color color);
    Color color;
    char* name;
};

typedef struct {
    Geometry* (*create)(void);
} _GeometryFabric;

Geometry* create_geometry(void);

Geometry* set_color(Geometry *self,Color color);

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point* (*create)(float x, float y);
} _PointFabric;

Point* create_point(float x, float y);


typedef struct {
    Geometry base;
    Point* p1;
    Point* p2;
} Line;


typedef struct {
    Line* (*create)(Point* p1, Point* p2);
} _LineFabric;

void draw_line(Geometry *geometry);

Line* create_line(Point* p1, Point* p2);



typedef struct {
    Geometry base;
    Point vertices[4];
} Rectangle;

typedef struct {
    Rectangle* (*create)(const Point* vertices);
} _RectangleFabric;

void draw_rectangle(Geometry *geometry);

Rectangle* create_rectangle(const Point* vertices);

extern const _GeometryFabric GeometryFabric;
extern const _PointFabric PointFabric;
extern const _LineFabric LineFabric;
extern const _RectangleFabric RectangleFabric;

#endif