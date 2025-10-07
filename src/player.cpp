#include <raylib.h>
#include "player.h"

Player::Player(int x, int y, int s) {
    pos_x = x;
    pos_y = y;
    size = s;
    speed = 3;
    color = YELLOW;
}

void Player::move_left(int size) {
    pos_x -= size;
}

void Player::move_right(int size) {
    pos_x += size;
}

void Player::move_up(int size) {
    pos_y -= size;
}

void Player::move_down(int size) {
    pos_y += size;
}

void Player::update() {
    const int screenwidth = GetScreenWidth();
    const int screenheight = GetScreenHeight();
}

void Player::set_color(Color c) {
    color = c;
}