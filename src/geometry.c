#include "geometry.h"

Geometry* create_geometry(void){
    Geometry* geometry = (Geometry*)malloc(sizeof(Geometry));
    return geometry;
}

Point* create_point(float x, float y){
    Point* point = (Point*)malloc(sizeof(Point));
    point->x = x;
    point->y = y;
    
    return point;
}

Color* create_color(float r, float g, float b){
    Color* color = (Color*)malloc(sizeof(Color));

    color->r = r;
    color->g = g;
    color->b = b;

    return color;
}

void draw_line(Geometry *geometry)
{
    Line* line = (Line *) geometry;

    glColor3f(geometry->color.r, geometry->color.g, geometry->color.b);


    glBegin(GL_LINES);


    glVertex2f(line->p1->x, line->p1->y);
    glVertex2f(line->p2->x, line->p2->y);



    glEnd();
}

Line* create_line(Point* p1, Point* p2) {
    Line* line = (Line*)malloc(sizeof(Line));
    line->p1 = p1;
    line->p2 = p2;
    line->base.draw = &draw_line;
    line->base.set_color = &set_color;
    line->base.name = "Line";
    line->base.color = (Color){
        .r = 0.0f,
        .g = 0.0f,
        .b = 0.0f
    };
    return line;
}


void draw_rectangle(Geometry *geometry)
{
    Rectangle *rectangle = (Rectangle *) geometry;
    glColor3f(geometry->color.r, geometry->color.g, geometry->color.b);

    glBegin(GL_QUADS);

    for (int i = 0; i < 4; i++) {
        glVertex2f(
            rectangle->vertices[i].x,
            rectangle->vertices[i].y
        );
    }


    glEnd();
}

Rectangle* create_rectangle(const Point* vertices){

    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->base.draw = &draw_rectangle;
    rectangle->base.set_color = &set_color;
    rectangle->base.name = "Rectangle";
    rectangle->base.color = (Color){
        .r = 0.0f,
        .g = 0.0f,
        .b = 0.0f
    };

    for (int i = 0; i < 4; i++) {
        rectangle->vertices[i] = vertices[i];
    }

    return rectangle;
}


Geometry* set_color(Geometry *self, Color color){
    self->color.r = color.r;
    self->color.g = color.g;
    self->color.b = color.b;
    return self;
}

const _GeometryFabric GeometryFabric = {
    .create = &create_geometry
};

const _PointFabric PointFabric = {
    .create = &create_point
};

const _ColorFabric ColorFabric = {
    .create = &create_color
};

const _LineFabric LineFabric = {
    .create = &create_line
};

const _RectangleFabric RectangleFabric = {
    .create = &create_rectangle
};