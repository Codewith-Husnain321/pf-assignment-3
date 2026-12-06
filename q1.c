
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DOT 0
#define LINE 1
#define TRIANGLE 2
#define SQUARE 3
#define RECTANGLE 4

#define AREA 1
#define PERIMETER 2
#define DISTANCE 3

// Structure definitions

struct Dot {
    int type;
    float x, y;
};

struct Line {
    int type;
    float x1, y1, x2, y2;
};

struct Triangle {
    int type;
    float x1, y1, x2, y2, x3, y3;
};

// Square layout was not specified in the assignment.
// We use bottom-left coordinates and side length.
struct Square {
    int type;
    float x, y, side;
};

struct Rectangle {
    int type;
    float x, y, width, height;
};

// Calculate distance between two points
float distance(float x1, float y1, float x2, float y2) {
    return sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1));
}

// Generic polymorphic function
float calculateProperty(void *shapePtr, int propertyType) {

    int type = *((int *)shapePtr);

    switch(type) {

        case DOT: {
            struct Dot *d = (struct Dot *)shapePtr;

            if(propertyType == DISTANCE)
                return distance(d->x, d->y, 0, 0);

            return 0;
        }

        case LINE: {
            struct Line *l = (struct Line *)shapePtr;

            float length = distance(
                l->x1, l->y1, l->x2, l->y2
            );

            if(propertyType == PERIMETER)
                return length;

            if(propertyType == DISTANCE)
                return distance(
                    (l->x1+l->x2)/2,
                    (l->y1+l->y2)/2,
                    0, 0
                );

            return 0;
        }

        case TRIANGLE: {
            struct Triangle *t = (struct Triangle *)shapePtr;

            float a = distance(t->x1,t->y1,t->x2,t->y2);
            float b = distance(t->x2,t->y2,t->x3,t->y3);
            float c = distance(t->x3,t->y3,t->x1,t->y1);

            if(propertyType == PERIMETER)
                return a+b+c;

            if(propertyType == AREA) {
                return fabs(
                    t->x1*(t->y2-t->y3) +
                    t->x2*(t->y3-t->y1) +
                    t->x3*(t->y1-t->y2)
                ) / 2.0;
            }

            if(propertyType == DISTANCE) {
                float cx = (t->x1+t->x2+t->x3)/3;
                float cy = (t->y1+t->y2+t->y3)/3;

                return distance(cx,cy,0,0);
            }

            return 0;
        }

        case SQUARE: {
            struct Square *s = (struct Square *)shapePtr;

            if(propertyType == AREA)
                return s->side*s->side;

            if(propertyType == PERIMETER)
                return 4*s->side;

            if(propertyType == DISTANCE)
                return distance(
                    s->x+s->side/2,
                    s->y+s->side/2,
                    0,0
                );

            return 0;
        }

        case RECTANGLE: {
            struct Rectangle *r = (struct Rectangle *)shapePtr;

            if(propertyType == AREA)
                return r->width*r->height;

            if(propertyType == PERIMETER)
                return 2*(r->width+r->height);

            if(propertyType == DISTANCE)
                return distance(
                    r->x+r->width/2,
                    r->y+r->height/2,
                    0,0
                );

            return 0;
        }

        default:
            return -1;
    }
}

int main() {

    // Dynamically allocate memory
    struct Dot *d = malloc(sizeof(struct Dot));
    struct Line *l = malloc(sizeof(struct Line));
    struct Triangle *t = malloc(sizeof(struct Triangle));
    struct Square *s = malloc(sizeof(struct Square));
    struct Rectangle *r = malloc(sizeof(struct Rectangle));

    if(d == NULL || l == NULL || t == NULL ||
       s == NULL || r == NULL) {

        printf("Memory allocation failed!\n");

        free(d);
        free(l);
        free(t);
        free(s);
        free(r);

        return 1;
    }

    // Initialize shapes
    *d = (struct Dot){DOT, 3, 4};

    *l = (struct Line){LINE, 0, 0, 3, 4};

    *t = (struct Triangle){TRIANGLE, 0, 0, 4, 0, 0, 3};

    *s = (struct Square){SQUARE, 0, 0, 4};

    *r = (struct Rectangle){RECTANGLE, 0, 0, 5, 3};

    // Store shapes in void pointer array
    void *shapes[5] = {d, l, t, s, r};

    char *names[5] = {
        "Dot", "Line", "Triangle", "Square", "Rectangle"
    };

    // Calculate properties
    for(int i = 0; i < 5; i++) {

        printf("\n%s\n", names[i]);

        printf("Area: %.2f\n",
            calculateProperty(shapes[i], AREA));

        printf("Perimeter/Length: %.2f\n",
            calculateProperty(shapes[i], PERIMETER));

        printf("Distance from origin: %.2f\n",
            calculateProperty(shapes[i], DISTANCE));
    }

    // Release memory
    free(d);
    free(l);
    free(t);
    free(s);
    free(r);

    return 0;
}
