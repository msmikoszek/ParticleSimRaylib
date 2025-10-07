
#include <cmath>
#include <random>
#include <vector>
#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include "player.h"
#include "particles.h"

#define ATTRACT_CONSTANT 1.f
#define REPEL_CONSTANT 1.f

using namespace std;

float get_pos_angle( float x1, float y1, float x2, float y2 ) { 
    /// Returns the angle of particle 2 from particle 1 measured from positive x
    if ( x2 == x1 && y2 < y1) {
        return -PI/2;
    }
    if ( x2 == x1 && y2 >= y1) {
        return PI/2;
    }
    
    float alpha = atan((y2-y1)/(x2-x1));
    if ( x2 < x1 ) alpha += PI;

    return alpha;
}

float euclidian_distance( float x1, float y1, float x2, float y2 ) {
    return sqrt( pow(x1+x2, 2.) + pow(y1+y2, 2.) );
}

void apply_attraction_force(Particle& p1, Particle& p2) {
    float d = euclidian_distance(p1.pos_x, p1.pos_y, p2.pos_x, p2.pos_y);
    float alpha = get_pos_angle(p1.pos_x, p1.pos_y, p2.pos_x, p2.pos_y);
    float f = ATTRACT_CONSTANT * p1.mass * p2.mass / pow(d, 2.);
    cout << alpha << " " << d << " " << f << endl;
    
    // apply forces
    Vector2 force_vector = Vector2{f*cos(alpha), f*sin(alpha)};
    p1.add_force(force_vector);
    p2.add_force(Vector2Scale(force_vector, -1.));
}

int main() {
    int mon_height = GetMonitorHeight(0);
    int mon_width = GetMonitorWidth(0);
    InitWindow(2000, 1500, "TestingGrounds");
    //InitWindow(MonWidth, MonHeight, "TestingGrounds");
    
    SetTargetFPS(60);
    // get screen parameters
    int scr_height = GetScreenHeight();
    int scr_width = GetScreenWidth();

    // define particle parameters
    int particle_size = 15;
    int particle_count = 3;
    float particle_mass = 1e4;

    // particles creation
    random_device dev;
    mt19937 rng(dev());
    uniform_real_distribution<float> rand_width((float)particle_size, (float)(scr_width-particle_size));
    uniform_real_distribution<float> rand_height((float)particle_size, (float)(scr_height-particle_size));
    
    vector<Particle> particles;
    for ( int i = 0; i < particle_count; i++ ) {
        particles.push_back(
            Particle(rand_width(rng), 
            rand_height(rng), 
            particle_size, 
            particle_mass*i)
        );
    }

    //Texture2D hud = LoadTexture("/home/firefly/Documents/Dev/C++/src/assets/bg.jpg");
    // Game Loop
    while(!WindowShouldClose()) {
        // Event Handling
        /*         if (IsKeyDown(KEY_RIGHT)) {
            player.move_right(player.speed);
        }
        if (IsKeyDown(KEY_LEFT)) {
            player.move_left(player.speed);
        }
        if (IsKeyDown(KEY_UP)) {
            player.move_up(player.speed);
        }
        if (IsKeyDown(KEY_DOWN)) {
            player.move_down(player.speed);
        } */

        // Adding Forces
        for (int i = 0; i < particle_count-1; i++) {
            for (int j = i+1; j < particle_count; j++) {
                apply_attraction_force(particles.at(i), particles.at(j));
            }
            cout << particles.at(i).velocity.x << endl;
        }

        // Updating Positions
        for ( int i = 0; i < particle_count; i++) {
            particles.at(i).update();
        }

        
        
        // Drawing
        BeginDrawing();
        ClearBackground(BLACK);
        //DrawTexture(hud, 0, 0, RED);

        // draw particles
        for (auto& p: particles) {
        DrawCircle(static_cast<int>(
            round(p.pos_x)), 
            static_cast<int>(round(p.pos_y)), 
            p.size, 
            p.color);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
