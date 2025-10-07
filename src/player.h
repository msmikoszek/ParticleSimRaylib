#include <raylib.h>

class Player {
    public:
        int pos_x;
        int pos_y;
        int size;
        int speed;
        Color color;

        Player(int, int, int);
        void update();
        void set_color(Color);
        void move_left(int);
        void move_right(int);
        void move_up(int);
        void move_down(int);
};