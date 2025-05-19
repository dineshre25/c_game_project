

#include "Point.h"


// Constructors/Destructor
/**
 * @brief Create a pointer to a point with coordinates (0, 0).
 *
 * @return Pointer to a point with coordinates (0, 0), or NULL if allocation fails.
 */
Point *init_at_origin(){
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
Point *init_point(const float x, const float y) {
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
 * @brief Free a point.
 *
 * @param \p Pointer to the point to be freed.
 */
void free_point(Point *p) {
    if (p == NULL) {
        printf("free_point - null pointer\n");
        return;
    }
    free(p);
}

/**
 * @brief Creates a copy of the source point.
 * @param p Pointer to the point from which coordinates are copied.
 * @return a pointer to the new Point if the copy is successful, NULL if the copy failed.
 */
Point* create_copy(const Point *p){
    if (p != NULL) {
		return init_point(p->x, p->y);
	}else{
		return NULL;
	}
}

/**
 * @brief Copies the coordinates of a source point to a destination point.
 *
 * This function copies the x and y coordinates from the source point (`src`) to the destination point (`dst`).
 * If either `src` or `dst` is NULL, an error message is printed and -1 is returned to indicate failure.
 *
 * @param src Pointer to the source point from which coordinates are copied.
 * @param dst Pointer to the destination point where the coordinates will be copied.
 * @return 0 if the copy is successful, -1 if either pointer is NULL.
 */
int copy_point(const Point *src, Point *dst) {
    if (src == NULL) {
        printf("copy_point - null pointer source\n");
        return -1;
    }
    if (dst == NULL) {
        printf("copy_point - null pointer destination\n");
        return -1;
    }
    dst->x = src->x;
    dst->y = src->y;
    return 0;
}






// Getters/Setters

/**
 * @brief Gets the X coordinate of a point.
 *
 * This function returns the x-coordinate of the given point. If the point is NULL,
 * a warning is printed and a predefined error value (FLT_MAX) is returned.
 *
 * @param p Pointer to the point from which the X coordinate is retrieved.
 * @return The X coordinate of the point, or FLT_MAX if the point is NULL.
 */
float get_x(Point *p) {
    if (p == NULL) {
        printf("get_x - null point\n");
        return FLT_MAX;  // Error value
    }
    return p->x;
}

/**
 * @brief Gets the Y coordinate of a point.
 *
 * This function returns the y-coordinate of the given point. If the point is NULL,
 * a warning is printed and a predefined error value (FLT_MAX) is returned.
 *
 * @param p Pointer to the point from which the Y coordinate is retrieved.
 * @return The Y coordinate of the point, or FLT_MAX if the point is NULL.
 */
float get_y(Point *p) {
    if (p == NULL) {
        printf("get_y - null point\n");
        return FLT_MAX;  // Error value
    }
    return p->y;
}

/**
 * @brief Modify the coordinates of a point.
 *
 * @param p Pointer to the point to be modified.
 * @param x The new x-coordinate.
 * @param y The new y-coordinate.
 */
void set_to(Point *p, const float x, const float y) {
    if (p == NULL) {
        printf("set_to - null pointer\n");
        return;
    }
    p->x = x;
    p->y = y;
}








// Methods

/**
 * Calculate the horizontal distance (only along x-axis) between two points.
 *
 * @param p1 Pointer to the first point.
 * @param p2 Pointer to the second point.
 * @return The horizontal distance between the two points, or -1 if either point is NULL.
 */
float distance_x(Point *p1, Point *p2) {
    if (p1 == NULL || p2 == NULL) {
        printf("distance_x - at least one of points is null\n");
        return -1;
    }

    return fabs(p2->x - p1->x);  // Only the x-axis distance
}

/**
 * Calculate the vertical distance (only along y-axis) between two points.
 *
 * @param p1 Pointer to the first point.
 * @param p2 Pointer to the second point.
 * @return The vertical distance between the two points, or -1 if either point is NULL.
 */
float distance_y(Point *p1, Point *p2) {
    if (p1 == NULL || p2 == NULL) {
        printf("distance_y - at least one of points is null\n");
        return -1;
    }

    return fabs(p2->y - p1->y);  // Only the x-axis distance
}



/**
 * Calculate the distance between two points.
 *
 * @param p1 Pointer to the first point.
 * @param p2 Pointer to the second point.
 * @return The distance the two points, or -1 if either point is NULL.
 */
float distance(Point *p1, Point *p2){
   if (p1 == NULL || p2 == NULL) {
       printf("distance - at least one of points is null\n");
       return -1;
   }

  float x= p1->x - p2->x;
  float y=  p1->y - p2->y;
  x=x*x;
  y=y*y;
  return sqrt(x+y);
}



/**
 * @brief Translate a point along the x-axis and the y-axis.
 *
 * This function adds the value 'x' to the current x-coordinate of the point and the value 'y'
 * to the current y-coordinate of the point.
 *
 * @param p Pointer to the point to be translated.
 * @param x The translation value for the x-coordinate.
 * @param y The translation value for the y-coordinate.
 */
void translate(Point *p, const float x, const float y) {
    if(p == NULL) {
        printf("translate_x - null pointer\n");
        return;
    }
    p->x += x;
    p->y += y;
}

/**
 * @brief Multiply the coordinates of a point by a scalar.
 *
 * This function multiplies both the x and y coordinates of the point by the scalar `a`.
 *
 * @param p Pointer to the point to be scaled.
 * @param a The scalar value to multiply the coordinates by.
 */
void scale_point(Point *p, const float a) {
    if(p == NULL) {
        printf("scale_point - null pointer\n");
        return;
    }
    p->x = p->x * a;
    p->y = p->y * a;
}


Point* add(Point *p1, Point* p2){
    if (p1 == NULL || p2 == NULL) {
        printf("add - null pointer\n");
        return NULL;
    }
    return init_point(p1->x+p2->x, p1->y+p2->y);
}

Point* substract(Point *p1, Point* p2){
    if (p1 == NULL || p2 == NULL) {
        printf("substract - null pointer\n");
        return NULL;
    }
    return init_point(p1->x-p2->x, p1->y-p2->y);
}


