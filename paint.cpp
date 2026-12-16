#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;
unsigned char copy_pic[1000][1000][3];

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

void resize(Picture& img, int new_size_H, int new_size_W) {
    int old_W, old_H;
    int old_x, old_y;
    int x = 0, y = 0;
    int i = 0;
    while (i < img.H) {
        int j = 0;
        while (j < img.W) {
            copy_pic[i][j][0] = img.pic[i][j][0];
            copy_pic[i][j][1] = img.pic[i][j][1];
            copy_pic[i][j][2] = img.pic[i][j][2];
            j++;
        }
        i++;
    }

    old_W = img.W;
    old_H = img.H;

    while (y < new_size_H) {
        x = 0;
        while (x < new_size_W) {
            old_x = x * old_W / new_size_H;
            old_y = y * old_H / new_size_H;
            img.pic[y][x][0] = copy_pic[old_y][old_x][0];
            img.pic[y][x][1] = copy_pic[old_y][old_x][1];
            img.pic[y][x][2] = copy_pic[old_y][old_x][2];
            x++;
        }
        y++;
    }
    img.W = new_size_W;
    img.H = new_size_H;
}

void stretch(Picture& img) {
    int new_dim_h, new_dim_w;

    cout << "------------------------" << endl;
    cout << "*-Enter new height-*" << endl;
    cin >> new_dim_h;
    cout << "*-Enter new width-*" << endl;
    cin >> new_dim_w;
    cout << "------------------------" << endl;
    while (!((new_dim_w >= 1) && (new_dim_w <= 1000) && (new_dim_h >= 1) && (new_dim_h <= 1000))) {
        cout << "------------------------" << endl;
        cout << "*-Enter new height : " << endl;
        cin >> new_dim_h;
        cout << "*-Enter new width : " << endl;
        cin >> new_dim_w;
        cout << "------------------------" << endl;
    }

    resize(Picture & img, new_dim_h, new_dim_w);
}





void scale(Picture& img) {
    int percent;
    int new_dim_h, new_dim_w;
    cout << "Enter scale percentage (for example, 150): " << endl;
    cin >> percent;

    while (percent < 1 || percent > 1000 ||
        img.W * percent / 100 < 1 ||
        img.W * percent / 100 > 1000 ||
        img.H * percent / 100 < 1 ||
        img.H * percent / 100 > 1000) {
        cout << "That scale would make the dimensions invalid. Enter another percentage:" << endl;
        cin >> percent;
    }

    new_dim_w = img.W * percent / 100;
    new_dim_h = img.H * percent / 100;

    resize(img, new_dim_w, new_dim_h);
}

void red(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][1] = 0; // green
            img.pic[y][x][2] = 0; // blue
            x++;
        }
        y++;
    }
}

void grey(Picture& img) {
    int y = 0, x = 0, avg;
    while (y < img.H) {
        x = 0;
        while (x < img.W) {
            avg = (img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2]) / 3;
            img.pic[y][x][0] = avg;
            img.pic[y][x][1] = avg;
            img.pic[y][x][2] = avg;
            x++;
        }
        y++;
    }
}

void mirror(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            copy_pic[y][x][0] = img.pic[y][x][0];
            copy_pic[y][x][1] = img.pic[y][x][1];
            copy_pic[y][x][2] = img.pic[y][x][2];
            x++;
        }
        y++;
    }

    y = 0;
    while (y < img.H) {
        int destination_x = 0;
        int source_x = img.W - 1;

        while (source_x >= 0) {
            img.pic[y][destination_x][0] = copy_pic[y][source_x][0];
            img.pic[y][destination_x][1] = copy_pic[y][source_x][1];
            img.pic[y][destination_x][2] = copy_pic[y][source_x][2];

            destination_x++;
            source_x--;
        }
        y++;
    }
}

void border(Picture& img) {
    int thickness, y = 0, x = 0;
    cout << "Enter the border thickness" << endl;
    cin >> thickness;
    while (y < img.H) {
        x = 0;
        while (x < img.W) {
            if ((y < thickness || y >= img.H - thickness) || (x < thickness || x >= img.W - thickness)) {
                img.pic[y][x][0] = 0;
                img.pic[y][x][1] = 0;
                img.pic[y][x][2] = 0;
            }
            x++;
        }
        y++;
    }
}
/*

void border(Picture &img) {
    int top, bottom, left, right, thickness;
    int step_out = 0;
    cout << "Enter the thickness";
    cin >> thickness;
    while (step_out < thickness) {
        top = top - 1;
        bottom = bottom + 1;
        left = left - 1;
        right = right + 1;

        int r = top;    
        while (r <= bottom) {
            int c = left;
            while (c <= right) {
                if (r == top || r == bottom || c == left || c == right) {
                    img.pic[r][c][0] = 0;
                    img.pic[r][c][1] = 0;
                    img.pic[r][c][2] = 0;
                }
                c++;
            }
            r++;
        }
        step_out++;
    }
}
*/


int read_number() {
    int number;
    cin >> number;
    return number;
}

void rectangle(Picture& img, int start_x, int start_y, int end_x, int end_y) {

    int left = start_x;
    int right = end_x;
    int top = start_y;
    int bottom = end_y;

    // Make sure left is smaller than right
    if (left > right) {
        int temp = left;
        left = right;
        right = temp;
    }

    // Make sure top is smaller than bottom
    if (top > bottom) {
        int temp = top;
        top = bottom;
        bottom = temp;
    }

    // Check that the rectangle is inside the picture
    if (left < 0 || top < 0 || right >= img.W || bottom >= img.H) {
        cout << "Keep the rectangle inside the picture." << endl;
        return;
    }

    int y = top;

    while (y <= bottom) {
        int x = left;

        while (x <= right) {

            if (y == top || y == bottom || x == left || x == right) {
                img.pic[y][x][0] = 0;
                img.pic[y][x][1] = 0;
                img.pic[y][x][2] = 0;
            }

            x++;
        }

        y++;
    }
}




int main() {
    img.W = 400;
    img.H = 300;
    int input;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;
            x++;
        }
        y++;
    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit | M: function menu\n";

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = 0;
                        img.pic[py][px][1] = 0;
                        img.pic[py][px][2] = 0;
                    }
                    dx++;
                }
                dy++;
            }
        }

        if (is_key_pressed('M')) {
            cout << "--------Function Menu--------" << endl;
            cout << "Press  : :  Function" << endl;
            cout << "1  :  stretch" << endl;
            cout << "2  :  scale" << endl;
            cout << "3  :  crop" << endl;
            cout << "4  :  border" << endl;
            cout << "5  :  frame" << endl;
            cout << "6  :  mirror" << endl;
            cout << "7  :  text" << endl;
            cout << "8  :  shape" << endl;
            cout << "9  :  rectangle" << endl;
            cout << "10 :  circle" << endl;
            cout << "11 :  triangle" << endl;
            cout << "12 :  arc" << endl;
            cout << "13 :  line" << endl;
            cout << "14 :  read_number" << endl;
            cout << "15 :  tint" << endl;
            cout << "16 :  grey" << endl;
            cout << "17 :  red" << endl;
            cout << "18 :  open BMP" << endl;
            cout << "----------------------------" << endl;
            cin >> input;
            if (input == 1) {
                stretch(img);
            }
            /*else if (choice == 2) {
                scale(img);
            }
            else if (choice == 3) {
                crop(img);
            }
            else if (choice == 4) {
                border(img);
            }
            else if (choice == 5) {
                frame(img);
            }
            else if (choice == 6) {
                mirror(img);
            }
            else if (choice == 7) {
                text(img);
            }
            else if (choice == 8) {
                shape(img);
            }
            else if (choice == 9) {
                rectangle(img);
            }
            else if (choice == 10) {
                circle(img);
            }
            else if (choice == 11) {
                triangle(img);
            }
            else if (choice == 12) {
                arc(img);
            }
            else if (choice == 13) {
                line(img);
            }
            else if (choice == 14) {
                int number = read_number();
                cout << "You entered: " << number << endl;
            }
            else if (choice == 15) {
                tint(img);
            }
            else if (choice == 16) {
                grey(img);
            }
            else if (choice == 17) {
                red(img);
            }
            else if (choice == 18) {
                open_bmp(img);
            }
            else {
                cout << "Invalid choice" << endl;
            }*/
        
        }
    }


    /*return 0;*/
    
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe
*/