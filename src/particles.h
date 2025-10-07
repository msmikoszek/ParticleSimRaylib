#pragma once
#include <raylib.h>

class Particle {
    public:
        float pos_x;
        float pos_y;
        int size;
        float mass;

        Color color;
        Vector2 velocity;

        // only used in the update cycle
        Vector2 total_force;

        Particle( float, float, int, float , Color c = YELLOW, Vector2 vel = Vector2{0,0});
        void update(); // update position and reset total force
        void add_force( Vector2 force );
        void apply_force();
};