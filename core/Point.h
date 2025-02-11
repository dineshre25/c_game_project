//
// Created by parallels on 2/4/25.
//

#ifndef POINT_H_
#define POINT_H_

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define ERROR_INT 999


// Définition de la structure Point
typedef struct {
    float x;  // Coordonnée x du point
    float y;  // Coordonnée y du point
} Point;



// Constructors/Destructor
Point *init_at_origin();

Point *init(float x, float y);

void free_point(Point *p);

Point* create_copy(const Point *p);

int copy_point(const Point *src, Point *dst);


// Getters/Setters
float get_x(Point *p);

float get_y(Point *p);

void set_to(Point *p, float x, float y);


// Methods
float distance_x(Point * p1, Point * p2);

float distance_y(Point * p1, Point * p2);

float distance(Point *p1, Point *p2);

void translate_x(Point *p, float x);

void translate_y(Point *p, float y);

void scale_point(Point *p, float a);

void div_point(Point *p, float a);

Point *create_add(const Point *p, const Point *q);

Point *create_dif(const Point *p, const Point *q);

void display(const Point *p);

#endif //POINT_H_
