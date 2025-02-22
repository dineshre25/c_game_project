//
// Created by parallels on 2/4/25.
//


#ifndef POINT_H_
#define POINT_H_

#include <stdlib.h>
#include <stdio.h>
#include <tgmath.h>
#include <float.h>


// Définition de la structure Point
typedef struct {
    float x;  // Coordonnée x du point
    float y;  // Coordonnée y du point
} Point;

Point *init_point_at_origin();

Point *init_point(float x, float y);

void display_point(const Point *p);

float get_X_point(Point *p);

float get_Y_point(Point *p);

float distance_X_two_points(Point * p1, Point * p2);

float distance_Y_two_points(Point * p1, Point * p2);

float distance_btw_two_points(Point *p1, Point *p2);

void set_point(Point *p, float x, float  y);

void free_point(Point *p);

void translate_x(Point *p, float x);

void translate_y(Point *p, float y);

void scale_point(Point *p, float a);

void div_point(Point *p, float a);

int copy_point(const Point *src, Point *dst);

Point *create_point_add(const Point *p, const Point *q);

Point *create_point_dif(const Point *p, const Point *q);


#endif //POINT_H_
