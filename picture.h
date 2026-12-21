/*
BSCS-26082
Waleed Ahmad
*/

#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

void resize(Picture& img, int new_size_H, int new_size_W);   // 1

void stretch(Picture& img);                   // 2

void scale(Picture& img);               // 3

void red(Picture& img);               // 4

void grey(Picture& img);               // 5

void mirror(Picture& img);                    // 6

void border(Picture& img);               // 7

int read_number();               // 8

void rectangle(Picture& img, int start_x, int start_y, int end_x, int end_y);               // 9

void circle(Picture& img, int center_x, int center_y, int radius);               // 10

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3);               // 11

void arc(Picture& img, int center_x, int center_y, int radius, int angle);               // 12

void line(Picture& img, int x1, int y1, int x2, int y2);               // 13

void shape(Picture& img, int center_x, int center_y, int radius, int sides);               // 14

void crop(Picture& img, int start_x, int start_y, int end_x, int end_y);               // 15

void frame(Picture& img);               // 16

void text(Picture& img);               // 17

void tint(Picture& img);               // 18

void open_bmp(Picture& img);               // 19


#endif // PICTURE_H