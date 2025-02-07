//
// Created by parallels on 2/4/25.
//

#ifndef POINT_H_
#define POINT_H_

// Définition de la structure Point
typedef struct {
    int x;  // Coordonnée x du point
    int y;  // Coordonnée y du point
} Point;

Point *init_point_at_origin();

Point *init_point(int x, int y);

void display_point(const Point *p);

int get_X_point(Point *p);

int get_Y_point(Point *p);

int distance_X_two_points(Point * p1, Point * p2);

int distance_Y_two_points(Point * p1, Point * p2);

void set_point(Point *p, int x, int y);

void free_point(Point *p);

void translate_x(Point *p, int x);

void translate_y(Point *p, int y);

void scale_point(Point *p, int a);

void div_point(Point *p, int a);

int copy_point(const Point *src, Point *dst);

Point *create_point_add(const Point *p, const Point *q);

Point *create_point_dif(const Point *p, const Point *q);


#endif //POINT_H_
