//
// Created by parallels on 2/4/25.
//

#include "point.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>


/**
 * @brief Create a pointer to a point with coordinates (0, 0).
 *
 * @return Pointer to a point with coordinates (0, 0), or NULL if allocation fails.
 */
Point *init_point_at_origin(){
    Point *p = (Point *)malloc(sizeof(Point));
    if (p == NULL) {
        fprintf(stderr, "init_point_at_origin - malloc failure\n");
        return NULL;
    }
    p->x = 0;
    p->y = 0;
    return p;
}

/**
 * @brief Create a pointer to a point with coordinates (x, y).
 *
 * @param x The x-coordinate of the point.
 * @param y The y-coordinate of the point.
 * @return Pointer to a point with coordinates (x, y), or NULL if allocation fails.
 */
Point *init_point(int x, int y) {
    Point *p = (Point *)malloc(sizeof(Point));
    if (p == NULL) {
        fprintf(stderr, "init_point - malloc failure\n");
        return NULL;
    }
    p->x = x;
    p->y = y;
    return p;
}

/**
 * @brief Displays the coordinates (x, y) of a point.
 *
 * @param p Pointer to the point whose coordinates are to be displayed.
 * @return 0 if the display is successful, -1 otherwise.
 */
int get_point(const Point *p) {
    if (p == NULL) {
        printf("get_point - null pointer\n");
        return -1;
    }
    printf("Point coordinates: (%d, %d)\n", p->x, p->y);
    return 0;
}

/**
 * @brief Modify the coordinates of a point.
 *
 * @param p Pointer to the point to be modified.
 * @param x The new x-coordinate.
 * @param y The new y-coordinate.
 * @return 0 if the setting is successful, -1 otherwise.
 */
int set_point(Point *p, int x, int y) {
    if (p == NULL) {
        printf("set_point - null pointer\n");
        return -1;
    }
    p->x = x;
    p->y = y;
    return 0;
}

/**
 * @brief Free a point.
 *
 * @param p Pointer to the point to be freed.
 * @return 0 if the free is successful, -1 otherwise.
 */
int free_point(Point *p) {
    if (p == NULL) {
        printf("free_point - null pointer\n");
        return -1;
    }
    free(p);
    return 0;
}

/**
 * @brief Translate a point along the x-axis.
 *
 * This function adds the value `x` to the current x-coordinate of the point.
 *
 * @param p Pointer to the point to be translated.
 * @param x The translation value for the x-coordinate.
 * @return 0 if the translation is successful, -1 otherwise.
 */
int translate_x(Point *p, int x) {
    if(p == NULL) {
        printf("translate_x - null pointer\n");
        return -1;
    }
    p->x += x;
    return 0;
}

/**
 * @brief Translate a point along the y-axis.
 *
 * This function adds the value `y` to the current y-coordinate of the point.
 *
 * @param p Pointer to the point to be translated.
 * @param y The translation value for the y-coordinate.
 * @return 0 if the translation is successful, -1 otherwise.
 */
int translate_y(Point *p, int y) {
    if(p == NULL) {
        printf("translate_y - null pointer\n");
        return -1;
    }
    p->y += y;
    return 0;
}

/**
 * @brief Multiply the coordinates of a point by a scalar.
 *
 * This function multiplies both the x and y coordinates of the point by the scalar `a`.
 *
 * @param p Pointer to the point to be scaled.
 * @param a The scalar value to multiply the coordinates by.
 * @return 0 if the scaling is successful, -1 otherwise.
 */
int scale_point(Point *p, int a) {
    if(p == NULL) {
        printf("scale_point - null pointer\n");
        return -1;
    }
    p->x = p->x * a;
    p->y = p->y * a;
    return 0;
}

/**
 * @brief Divide the coordinates of a point by a scalar.
 *
 * This function divides both the x and y coordinates of the point by the scalar `a`.
 * It ensures that `a` is not zero to avoid division by zero errors.
 *
 * @param p Pointer to the point whose coordinates are to be divided.
 * @param a The scalar value to divide the coordinates by.
 * @return 0 if the division is successful, -1 otherwise.
 */
int div_point(Point *p, int a) {
    if(p == NULL) {
        printf("div_point - null pointer\n");
        return -1;
    }
    if(a == 0) {
        printf("div_point - division by 0 impossible\n");
        return -1;
    }
    p->x = p->x / a;
    p->y = p->y / a;
    return 0;
}



/*

// Copie les coordonnées d'un point source vers un point destination
int copy_point(const Point *src, Point *dst);  // src est en lecture seule, donc const

// Additionne deux points et retourne un nouveau point (n'oublie pas l'allocation mémoire)
Point *create_point_sum(const Point *p, const Point *q);

// Soustrait deux points et retourne un nouveau point (n'oublie pas l'allocation mémoire)
Point *create_point_difference(const Point *p, const Point *q);



*/
