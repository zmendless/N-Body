#include "raylib.h"
#include <stdlib.h>
#include <math.h>

#define BODY_COUNT 50

typedef struct {
    double x, y, vx, vy;
    int mass, radius;
    Color material;
} Body;

Body bodies[BODY_COUNT];

double newton_force(double r2, int m1, int m2) {
    const double G = 0.1;
    return G * (m1 * m2) / r2;
}

void update() {
    for(int i = 0; i < BODY_COUNT; i++) {
        Body* b1 = &bodies[i];
        for(int j = i + 1; j < BODY_COUNT; j++) {
            Body* b2 = &bodies[j];
            double dx = b1->x - b2->x;
            double dy = b1->y - b2->y;
            double dist2 = dx * dx + dy * dy + 10.0;
            double dist = sqrt(dist2);
            double force = newton_force(dist2, b1->mass, b2->mass);
            double fx = force * dx / dist;
            double fy = force * dy / dist;

            b1->vx -= fx / b1->mass;
            b1->vy -= fy / b1->mass;
            b2->vx += fx / b2->mass;
            b2->vy += fy / b2->mass;
        }
    }

    for(int i = 0; i < BODY_COUNT; i++) {
        Body* b = &bodies[i];
        b->x += b->vx;
        b->y += b->vy;
    }
}

void initalize_bodies() {
    for(int i = 0; i < BODY_COUNT; i++) {
        Body b;
        b.x = rand() % 1200;
        b.y = rand() % 800;
        b.radius = 10;
        b.mass = 1.0;
        b.material = (Color){255,255,255,255};
        bodies[i] = b;
    }
}

void draw_bodies() {
    for(int i = 0; i < BODY_COUNT; i++) {
        Body b = bodies[i];
        DrawCircle(b.x, b.y, b.radius, b.material);
    }
}

int main(void) {
    InitWindow(1200, 800, "N Body Problem");

    SetTargetFPS(999);

    initalize_bodies();

    while(!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(BLACK);
        draw_bodies();

        EndDrawing();

        update();
    }
}
