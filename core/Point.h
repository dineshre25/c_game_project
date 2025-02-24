//
// Created by parallels on 2/4/25.
//

#ifndef POINT_H_
#define POINT_H_


#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <float.h>



// Définition de la structure Point
typedef struct {
    float x;  // Coordonnée x du point
    float y;  // Coordonnée y du point
} Point;



// Constructors/Destructors
Point *init_at_origin();

Point *init(const float x, const float y);

void free_point(Point *p);

Point* create_copy(const Point *p);

int copy_point(const Point *src, Point *dst);



// Getters/Setters
float get_x(Point *p);

float get_y(Point *p);

void set_to(Point *p, const float x, const float y);



// Methods
float distance_x(Point * p1, Point * p2);

float distance_y(Point * p1, Point * p2);

float distance(Point *p1, Point *p2);

void translate_x(Point *p, const float x);

void translate_y(Point *p, const float y);

void scale_point(Point *p, const float a);

void div_point(Point *p, const float a);

Point *create_add(const Point *p, const Point *q);

Point *create_dif(const Point *p, const Point *q);



void display(const Point *p);



#endif //POINT_H_
