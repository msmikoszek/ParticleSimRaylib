#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include "particles.h"

Particle::Particle (float x, float y, int size, float mass, Color c, Vector2 vel ) 
    : color(c), velocity(vel) {
    pos_x = x;
    pos_y = y;
    this->size = size;

    this->mass = mass;
    velocity = vel;
    total_force = Vector2{ 0,0 };

}

void Particle::update() {
    this->apply_force();

    pos_x += velocity.x;
    pos_y += velocity.y;

    // collision with window border
    if (pos_x > GetScreenWidth()-size) {
        pos_x = GetScreenWidth()-size;
        velocity.x = -velocity.x;
    }
    if (pos_x < size) {
        pos_x = size;
        velocity.x = -velocity.x;
    }
        if (pos_y > GetScreenHeight()-size) {
        pos_y = GetScreenHeight()-size;
        velocity.y = -velocity.y;
    }
    if (pos_y < size) {
        pos_y = size;
        velocity.y = -velocity.y;
    }

    total_force = Vector2{ 0, 0 };
}

void Particle::add_force(Vector2 force) {
    total_force = Vector2Add(total_force, force);
    color = RED;
    std::cout << "force added! " << total_force.x << " " << total_force.y << std::endl;
}

void Particle::apply_force() {
    Vector2 a = Vector2Scale(total_force, 1./mass);
    velocity = Vector2Add(velocity, a);
    std::cout << "forces applied! " << total_force.x << std::endl;
}