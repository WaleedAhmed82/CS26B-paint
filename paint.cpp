    #include "picture.h"
    #include "helper.h"
    #include <iostream>
    #include <fstream>
    #include <cmath>

    using namespace std;
    unsigned char copy_pic[1000][1000][3];

    Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.



    void drawLine(Picture& img, int x1, int y1, int x2, int y2) {

        int dx, dy, steps;
        int x_distance, y_distance, x_move, y_move, x, y;

        dx = x2 - x1;
        dy = y2 - y1;
        steps = dx;

        if (steps < 0) {
            steps = -steps;
        }

        if (dy < 0) {
            dy = -dy;
        }

        if (dy > steps) {
            steps = dy;
        }

        if (steps == 0) {
            if (x1 >= 0 && x1 < img.W) {
                if (y1 >= 0 && y1 < img.H) {
                    img.pic[y1][x1][0] = 0;
                    img.pic[y1][x1][1] = 0;
                    img.pic[y1][x1][2] = 0;
                }
            }
            return;
        }

        int i = 0;

        while (i <= steps) {

            x_distance = x2 - x1;
            y_distance = y2 - y1;

            x_move = x_distance * i / steps;
            y_move = y_distance * i / steps;

            x = x1 + x_move;
            y = y1 + y_move;

            if (x >= 0 && x < img.W) {
                if (y >= 0 && y < img.H) {
                    img.pic[y][x][0] = 0;
                    img.pic[y][x][1] = 0;
                    img.pic[y][x][2] = 0;
                }
            }

            i++;
        }
    }




    void resize(Picture& img, int new_size_H, int new_size_W) {
        int old_W, old_H;
        int old_x, old_y;
        int x = 0, y = 0;
        int i = 0, j = 0;

        while (i < img.H) {
            j = 0;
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
                old_x = x * old_W / new_size_W;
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

        resize(img, new_dim_h, new_dim_w);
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

        resize(img, new_dim_h, new_dim_w);
    }

    void red(Picture& img) {
        int y = 0, x;
        while (y < img.H) {
            x = 0;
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

        if (thickness <= 0 || thickness > img.W || thickness > img.H) {
            cout << "Invalid thickness" << endl;
            return;
        }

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

        if (left < 0 || top < 0 || right >= img.W || bottom >= img.H ||
            left > right || top > bottom) {
            cout << "Invalid rectangle coordinates." << endl;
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




    void arc(Picture& img, int center_x, int center_y, int radius, int angle) {

        float a = 0;

        while (a <= angle) {

            float radians = a * 3.14159 / 180;

            int x = center_x + radius * cos(radians);
            int y = center_y - radius * sin(radians);

            if (x >= 0 && x < img.W && y >= 0 && y < img.H) {

                img.pic[y][x][0] = 0;
                img.pic[y][x][1] = 0;
                img.pic[y][x][2] = 0;
            }

            a = a + 0.1;
        }
    }




    void line(Picture& img, int x1, int y1, int x2, int y2) {
        drawLine(img, x1, y1, x2, y2);
    }






    void circle(Picture& img, int center_x, int center_y, int radius) {
        int y = center_y - radius;

        while (y <= center_y + radius) {
          int x = center_x - radius;
            while (x <= center_x + radius) {
                if (x >= 0 && x < img.W) {
                    if (y >= 0 && y < img.H) {
                        int dx = x - center_x;
                        int dy = y - center_y;

                        int distance = dx * dx + dy * dy;
                        int r = radius * radius;

                        if (distance >= r - radius && distance <= r + radius) {
                            img.pic[y][x][0] = 0;
                            img.pic[y][x][1] = 0;
                            img.pic[y][x][2] = 0;
                        }
                    }
                }
               x++;
            }
           y++;
        }
    }


      


    void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3) {

        drawLine(img, x1, y1, x2, y2);

        drawLine(img, x2, y2, x3, y3);

        drawLine(img, x3, y3, x1, y1);
    }


    void shape(Picture& img, int center_x, int center_y, int radius, int sides) {

        int x[6];
        int y[6];
        float angle, sides_angle, radians;
        int i = 0, next;


        if (sides < 3 || sides > 6) {
            cout << "Invalid number of sides" << endl;
            return;
        }

        angle = 0;
        sides_angle = 360.0 / sides;

        while (i < sides) {
            radians = angle * 3.14159 / 180;

            x[i] = center_x + radius * cos(radians);
            y[i] = center_y - radius * sin(radians);
            angle = angle + sides_angle;
            i++;
        }

        i = 0;
        while (i < sides) {
            next = i + 1;
            if (next == sides) {
                next = 0;
            }
            line(img, x[i], y[i], x[next], y[next]);
            i++;
        }
    }



    void crop(Picture& img, int start_x, int start_y, int end_x, int end_y) {

        if ((start_x < 0 || start_y < 0) || (end_x > img.W || end_y > img.H) || (start_x >= end_x || start_y >= end_y) ) {
            cout << "Invalid crop coordinates" << endl;
            return;
        }



        int new_H, new_W;
        int y = 0, x = 0;

        new_W = end_x - start_x;
        new_H = end_y - start_y;


        while (y < new_H) {
            x = 0;
            while (x < new_W) {
                copy_pic[y][x][0] = img.pic[start_y + y][start_x + x][0];
                copy_pic[y][x][1] = img.pic[start_y + y][start_x + x][1];
                copy_pic[y][x][2] = img.pic[start_y + y][start_x + x][2];
                x++;
            }
            y++;
        }

        y = 0;
        while (y < new_H) {
            x = 0;
            while (x < new_W) {
                img.pic[y][x][0] = copy_pic[y][x][0];
                img.pic[y][x][1] = copy_pic[y][x][1];
                img.pic[y][x][2] = copy_pic[y][x][2];
                x++;
            }
            y++;
        }
        img.W = new_W;
        img.H = new_H;
    }


    void frame(Picture& img) {

        int thickness, choice;
        int red, green, blue;

        cout << "Enter frame thickness: ";
        cin >> thickness;

        while (thickness < 1 || img.W + 2 * thickness > 1000 ||
            img.H + 2 * thickness > 1000) {

            cout << "Invalid thickness. Enter again: ";
            cin >> thickness;
        }

        cout << "Choose frame colour:" << endl;
        cout << "1. Black" << endl;
        cout << "2. White" << endl;
        cout << "3. Red" << endl;
        cout << "4. Blue" << endl;
        cout << "5. Green" << endl;
        cout << "6. Yellow" << endl;

        cin >> choice;

        while (choice < 1 || choice > 6) {
            cout << "Invalid choice. Choose again: ";
            cin >> choice;
        }

        if (choice == 1) {
            red = 0;
            green = 0;
            blue = 0;
        }
        else if (choice == 2) {
            red = 255;
            green = 255;
            blue = 255;
        }
        else if (choice == 3) {
            red = 255;
            green = 0;
            blue = 0;
        }
        else if (choice == 4) {
            red = 0;
            green = 0;
            blue = 255;
        }
        else if (choice == 5) {
            red = 0;
            green = 255;
            blue = 0;
        }
        else {
            red = 255;
            green = 255;
            blue = 0;
        }

        int old_W = img.W;
        int old_H = img.H;

        int new_W = old_W + 2 * thickness;
        int new_H = old_H + 2 * thickness;

        // Save original picture
        int y = 0;

        while (y < old_H) {
            int x = 0;

            while (x < old_W) {
                copy_pic[y][x][0] = img.pic[y][x][0];
                copy_pic[y][x][1] = img.pic[y][x][1];
                copy_pic[y][x][2] = img.pic[y][x][2];

                x++;
            }

            y++;
        }

        // Fill the enlarged picture with frame colour
        y = 0;

        while (y < new_H) {
            int x = 0;

            while (x < new_W) {
                img.pic[y][x][0] = red;
                img.pic[y][x][1] = green;
                img.pic[y][x][2] = blue;

                x++;
            }

            y++;
        }

        // Put original picture in the centre
        y = 0;

        while (y < old_H) {
            int x = 0;

            while (x < old_W) {
                img.pic[y + thickness][x + thickness][0] = copy_pic[y][x][0];
                img.pic[y + thickness][x + thickness][1] = copy_pic[y][x][1];
                img.pic[y + thickness][x + thickness][2] = copy_pic[y][x][2];

                x++;
            }

            y++;
        }

        img.W = new_W;
        img.H = new_H;
    }




    void text(Picture& img) {

        int A[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,1,1,1,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 }
        };

        int B[7][5] = {
            { 1,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,1,1,1,0 }
        };

        int C[7][5] = {
            { 0,1,1,1,1 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 0,1,1,1,1 }
        };

        int D[7][5] = {
            { 1,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,1,1,1,0 }
        };

        int E[7][5] = {
            { 1,1,1,1,1 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,1,1,1,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,1,1,1,1 }
        };

        int F[7][5] = {
            { 1,1,1,1,1 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,1,1,1,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 }
        };

        int G[7][5] = {
            { 0,1,1,1,1 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,1,1,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,1 }
        };

        int H[7][5] = {
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,1,1,1,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 }
        };

        int I[7][5] = {
            { 1,1,1,1,1 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 1,1,1,1,1 }
        };

        int J[7][5] = {
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,0 }
        };

        int K[7][5] = {
            { 1,0,0,0,1 },
            { 1,0,0,1,0 },
            { 1,0,1,0,0 },
            { 1,1,0,0,0 },
            { 1,0,1,0,0 },
            { 1,0,0,1,0 },
            { 1,0,0,0,1 }
        };

        int L[7][5] = {
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,1,1,1,1 }
        };

        int M[7][5] = {
            { 1,0,0,0,1 },
            { 1,1,0,1,1 },
            { 1,0,1,0,1 },
            { 1,0,1,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 }
        };

        int N[7][5] = {
            { 1,0,0,0,1 },
            { 1,1,0,0,1 },
            { 1,0,1,0,1 },
            { 1,0,0,1,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 }
        };

        int O[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,0 }
        };

        int P[7][5] = {
            { 1,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,1,1,1,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 }
        };

        int Q[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,1,0,1 },
            { 1,0,0,1,0 },
            { 0,1,1,0,1 }
        };

        int R[7][5] = {
            { 1,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,1,1,1,0 },
            { 1,0,1,0,0 },
            { 1,0,0,1,0 },
            { 1,0,0,0,1 }
        };

        int S[7][5] = {
            { 0,1,1,1,1 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 0,1,1,1,0 },
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 1,1,1,1,0 }
        };

        int T[7][5] = {
            { 1,1,1,1,1 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 }
        };

        int U[7][5] = {
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,0 }
        };

        int V[7][5] = {
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,0,1,0 },
            { 0,0,1,0,0 }
        };

        int W[7][5] = {
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 1,0,1,0,1 },
            { 1,0,1,0,1 },
            { 1,1,0,1,1 },
            { 1,0,0,0,1 }
        };

        int X[7][5] = {
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,0,1,0 },
            { 0,0,1,0,0 },
            { 0,1,0,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 }
        };

        int Y[7][5] = {
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,0,1,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 }
        };

        int Z[7][5] = {
            { 1,1,1,1,1 },
            { 0,0,0,0,1 },
            { 0,0,0,1,0 },
            { 0,0,1,0,0 },
            { 0,1,0,0,0 },
            { 1,0,0,0,0 },
            { 1,1,1,1,1 }
        };

        int zero[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,1,1 },
            { 1,0,1,0,1 },
            { 1,1,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,0 }
        };

        int one[7][5] = {
            { 0,0,1,0,0 },
            { 0,1,1,0,0 },
            { 1,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 0,0,1,0,0 },
            { 1,1,1,1,1 }
        };

        int two[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 0,0,0,0,1 },
            { 0,0,0,1,0 },
            { 0,0,1,0,0 },
            { 0,1,0,0,0 },
            { 1,1,1,1,1 }
        };

        int three[7][5] = {
            { 1,1,1,1,0 },
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 0,1,1,1,0 },
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 1,1,1,1,0 }
        };

        int four[7][5] = {
            { 0,0,0,1,0 },
            { 0,0,1,1,0 },
            { 0,1,0,1,0 },
            { 1,0,0,1,0 },
            { 1,1,1,1,1 },
            { 0,0,0,1,0 },
            { 0,0,0,1,0 }
        };

        int five[7][5] = {
            { 1,1,1,1,1 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,1,1,1,0 },
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 1,1,1,1,0 }
        };

        int six[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,0 },
            { 1,0,0,0,0 },
            { 1,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,0 }
        };

        int seven[7][5] = {
            { 1,1,1,1,1 },
            { 0,0,0,0,1 },
            { 0,0,0,1,0 },
            { 0,0,1,0,0 },
            { 0,1,0,0,0 },
            { 0,1,0,0,0 },
            { 0,1,0,0,0 }
        };

        int eight[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,0 }
        };

        int nine[7][5] = {
            { 0,1,1,1,0 },
            { 1,0,0,0,1 },
            { 1,0,0,0,1 },
            { 0,1,1,1,1 },
            { 0,0,0,0,1 },
            { 0,0,0,0,1 },
            { 0,1,1,1,0 }
        };

        char message[100];
        int start_x, start_y;
        int i = 0;

        cout << "Enter text: ";
        cin.ignore(1000, '\n');
        cin.getline(message, 100);

        cout << "Enter starting X: ";
        cin >> start_x;

        cout << "Enter starting Y: ";
        cin >> start_y;

        int current_x = start_x;

        while (message[i] != '\0') {

            char ch = message[i];

            if (ch >= 'a' && ch <= 'z') {
                ch = ch - 32;
            }

            int y = 0;

            while (y < 7) {

                int x = 0;

                while (x < 5) {

                    int pixel = 0;

                    if (ch == 'A') {
                        pixel = A[y][x];
                    }
                    else if (ch == 'B') {
                        pixel = B[y][x];
                    }
                    else if (ch == 'C') {
                        pixel = C[y][x];
                    }
                    else if (ch == 'D') {
                        pixel = D[y][x];
                    }
                    else if (ch == 'E') {
                        pixel = E[y][x];
                    }
                    else if (ch == 'F') {
                        pixel = F[y][x];
                    }
                    else if (ch == 'G') {
                        pixel = G[y][x];
                    }
                    else if (ch == 'H') pixel = H[y][x];
                    else if (ch == 'I') pixel = I[y][x];
                    else if (ch == 'J') pixel = J[y][x];
                    else if (ch == 'K') pixel = K[y][x];
                    else if (ch == 'L') pixel = L[y][x];
                    else if (ch == 'M') pixel = M[y][x];
                    else if (ch == 'N') pixel = N[y][x];
                    else if (ch == 'O') pixel = O[y][x];
                    else if (ch == 'P') pixel = P[y][x];
                    else if (ch == 'Q') pixel = Q[y][x];
                    else if (ch == 'R') pixel = R[y][x];
                    else if (ch == 'S') pixel = S[y][x];
                    else if (ch == 'T') pixel = T[y][x];
                    else if (ch == 'U') pixel = U[y][x];
                    else if (ch == 'V') pixel = V[y][x];
                    else if (ch == 'W') pixel = W[y][x];
                    else if (ch == 'X') pixel = X[y][x];
                    else if (ch == 'Y') pixel = Y[y][x];
                    else if (ch == 'Z') pixel = Z[y][x];
                    else if (ch == '0') pixel = zero[y][x];
                    else if (ch == '1') pixel = one[y][x];
                    else if (ch == '2') pixel = two[y][x];
                    else if (ch == '3') pixel = three[y][x];
                    else if (ch == '4') pixel = four[y][x];
                    else if (ch == '5') pixel = five[y][x];
                    else if (ch == '6') pixel = six[y][x];
                    else if (ch == '7') pixel = seven[y][x];
                    else if (ch == '8') pixel = eight[y][x];
                    else if (ch == '9') pixel = nine[y][x];

                    int draw_x = current_x + x;
                    int draw_y = start_y + y;

                    if (pixel == 1 &&
                        draw_x >= 0 && draw_x < img.W &&
                        draw_y >= 0 && draw_y < img.H) {

                        img.pic[draw_y][draw_x][0] = 255;
                        img.pic[draw_y][draw_x][1] = 0;
                        img.pic[draw_y][draw_x][2] = 0;
                    }

                    x++;
                }

                y++;
            }

            current_x = current_x + 6;
            i++;
        }
    }




    void tint(Picture& img) {

        int choice, percentage;
        int red, green, blue, x = 0, y = 0;

        cout << "Choose tint colour:" << endl;
        cout << "1. Red" << endl;
        cout << "2. Green" << endl;
        cout << "3. Blue" << endl;
        cout << "4. Yellow" << endl;
        cout << "5. White" << endl;
        cout << "6. Black" << endl;

        cin >> choice;

        while (choice < 1 || choice > 6) {
            cout << "Invalid choice. Choose again: ";
            cin >> choice;
        }

        cout << "Enter tint percentage (0-100): ";
        cin >> percentage;

        while (percentage < 0 || percentage > 100) {
            cout << "Invalid percentage. Enter again: ";
            cin >> percentage;
        }

        if (choice == 1) {
            red = 255;
            green = 0;
            blue = 0;
        }
        else if (choice == 2) {
            red = 0;
            green = 255;
            blue = 0;
        }
        else if (choice == 3) {
            red = 0;
            green = 0;
            blue = 255;
        }
        else if (choice == 4) {
            red = 255;
            green = 255;
            blue = 0;
        }
        else if (choice == 5) {
            red = 255;
            green = 255;
            blue = 255;
        }
        else {
            red = 0;
            green = 0;
            blue = 0;
        }

        y = 0;
        while (y < img.H) {
            x = 0;
            while (x < img.W) {

                img.pic[y][x][0] =
                    (img.pic[y][x][0] * (100 - percentage)
                        + red * percentage) / 100;

                img.pic[y][x][1] =
                    (img.pic[y][x][1] * (100 - percentage)
                        + green * percentage) / 100;

                img.pic[y][x][2] =
                    (img.pic[y][x][2] * (100 - percentage)
                        + blue * percentage) / 100;

                x++;
            }

            y++;
        }
    }



    void open_bmp(Picture& img) {
        int bytes, x, y, padding, k;
        int width, height, pixelOffset;
        int top, bottom;
        unsigned char temp;
        char filename[100];
        char data[54];

        cout << "Enter BMP filename: ";
        cin >> filename;

        ifstream file(filename, ios::in | ios::binary);
        if (!file) {
            cout << "Error opening file" << endl;
            return;
        }

        file.read(data, 54);
        bytes = file.gcount();

        if (bytes < 54) {
            cout << "BMP header could not be read" << endl;
            file.close();
            return;
        }

        if (data[0] != 0x42 || data[1] != 0x4D) {
            cout << "Not a BMP file" << endl;
            file.close();
            return;
        }

        if (data[28] != 0x18 || data[29] != 0) {
            cout << "Only 24-bit BMP files supported" << endl;
            file.close();
            return;
        }

        width = *((int*)&data[18]);
        height = *((int*)&data[22]);
        pixelOffset = *((int*)&data[10]);

        if (pixelOffset != 54) {
            cout << "Unsupported pixel offset" << endl;
            file.close();
            return;
        }

        if (width <= 0 || height <= 0 ||
            width > 1000 || height > 1000) {
            cout << "Invalid image dimensions" << endl;
            file.close();
            return;
        }

        padding = 0;

        if ((width * 3) % 4 != 0) {
            padding = 4 - ((width * 3) % 4);
        }

        y = 0;
        while (y < height) {
            file.read((char*)img.pic[y], 3 * width);
            if (!file) {
                cout << "Error reading pixel data" << endl;
                file.close();
                return;
            }

            file.ignore(padding);
            if (!file) {
                cout << "Error reading BMP padding" << endl;
                file.close();
                return;
            }
            y++;
        }

        file.close();

        top = 0;
        bottom = height - 1;

        while (top < bottom) {
            x = 0;
            while (x < width) {
                k = 0;
                while (k < 3) {
                    temp = img.pic[top][x][k];
                    img.pic[top][x][k] = img.pic[bottom][x][k];
                    img.pic[bottom][x][k] = temp;
                    k++;
                }
                x++;
            }
            top++;
            bottom--;
        }

        y = 0;
        while (y < height) {
            x = 0;
            while (x < width) {
                temp = img.pic[y][x][0];
                img.pic[y][x][0] = img.pic[y][x][2];
                img.pic[y][x][2] = temp;
                x++;
            }
            y++;
        }
        img.W = width;
        img.H = height;
        cout << "Image loaded successfully!" << endl;
    }










    int main() {
        img.W = 400;
        img.H = 300;
        int input;




        bool circle_mode = false;
        bool drawing_circle = false;

        int center_x = 0;
        int center_y = 0;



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
            if (is_mouse_left_down() && !circle_mode) {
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


            if (circle_mode) {

                if (is_mouse_left_pressed()) {
                    Position pos = get_mouse_pos();

                    center_x = pos.x;
                    center_y = pos.y;

                    drawing_circle = true;
                }

                if (drawing_circle) {
                    if (!is_mouse_left_down()) {
                        Position pos = get_mouse_pos();

                        int dx = pos.x - center_x;
                        int dy = pos.y - center_y;

                        int radius = sqrt(dx * dx + dy * dy);

                        circle(img, center_x, center_y, radius);

                        drawing_circle = false;
                        circle_mode = false;
                    }
                }
            }


            if (is_key_pressed('M')) {
                cout << ":-:-----------Function Menu-----------:-:" << endl;
                cout << ":-:-                                 -:-:" << endl;
                cout << ":-:-  ****************************   -:-:" << endl;
                cout << ":-:-  * Press   : :     Function *   -:-:" << endl;
                cout << ":-:-  ****************************   -:-:" << endl;
                cout << ":-:-                                 -:-:" << endl;
                cout << ":-:-    1       : :     stretch      -:-:" << endl;
                cout << ":-:-    2       : :     scale        -:-:" << endl;
                cout << ":-:-    3       : :     crop         -:-:" << endl;
                cout << ":-:-    4       : :     border       -:-:" << endl;
                cout << ":-:-    5       : :     frame        -:-:" << endl;
                cout << ":-:-    6       : :     mirror       -:-:" << endl;
                cout << ":-:-    7       : :     text         -:-:" << endl;
                cout << ":-:-    8       : :     shape        -:-:" << endl;
                cout << ":-:-    9       : :     rectangle    -:-:" << endl;
                cout << ":-:-    10      : :     circle       -:-:" << endl;
                cout << ":-:-    11      : :     triangle     -:-:" << endl;
                cout << ":-:-    12      : :     arc          -:-:" << endl;
                cout << ":-:-    13      : :     line         -:-:" << endl;
                cout << ":-:-    14      : :     read_number  -:-:" << endl;
                cout << ":-:-    15      : :     tint         -:-:" << endl;
                cout << ":-:-    16      : :     grey         -:-:" << endl;
                cout << ":-:-    17      : :     red          -:-:" << endl;
                cout << ":-:-    18      : :     open BMP     -:-:" << endl;
                cout << "                                         " << endl;
                cout << ":-:-----------------------------------:-:" << endl;
                cin >> input;

                if (input == 1) {
                    stretch(img);
                }
                else if (input == 2) {
                    scale(img);
                }
                else if (input == 3) {
                    int sx, sy, ex, ey;
                    cout << "Enter start X and Y: ";
                    cin >> sx >> sy;
                    cout << "Enter end X and Y: ";
                    cin >> ex >> ey;
                    crop(img, sx, sy, ex, ey);
                }
                else if (input == 4) {
                    border(img);
                }
                else if (input == 5) {
                    frame(img);
                }
                else if (input == 6) {
                    mirror(img);
                }
                else if (input == 7) {
                    text(img);
                }
                else if (input == 8) {
                    int cx, cy, radius, sides;
                    cout << "Enter center X, center Y, radius and sides: ";
                    cin >> cx >> cy >> radius >> sides;
                    shape(img, cx, cy, radius, sides);
                }
                else if (input == 9) {
                    int sx, sy, ex, ey;
                    cout << "Enter start X and Y: ";
                    cin >> sx >> sy;
                    cout << "Enter end X and Y: ";
                    cin >> ex >> ey;
                    rectangle(img, sx, sy, ex, ey);
                }
                else if (input == 10) {
                    circle_mode = true;
                }
                else if (input == 11) {
                    int x1, y1, x2, y2, x3, y3;
                    cout << "Enter three points (x1 y1), (x2 y2),(x3 y3) : ";
                    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
                    triangle(img, x1, y1, x2, y2, x3, y3);
                }
                else if (input == 12) {
                    int cx, cy, radius, angle;
                    cout << "Enter center X, center Y, radius and angle: ";
                    cin >> cx >> cy >> radius >> angle;
                    arc(img, cx, cy, radius, angle);
                }
                else if (input == 13) {
                    int x1, y1, x2, y2;
                    cout << "Enter two points (x y): ";
                    cin >> x1 >> y1 >> x2 >> y2;
                    line(img, x1, y1, x2, y2);
                }
                else if (input == 14) {
                    int number = read_number();
                    cout << "You entered: " << number << endl;
                }
                else if (input == 15) {
                    tint(img);
                }
                else if (input == 16) {
                    grey(img);
                }
                else if (input == 17) {
                    red(img);
                }
                else if (input == 18) {
                    open_bmp(img);
                }
                else {
                    cout << "Invalid choice" << endl;
                }
            }
        }


        /*return 0;*/
    
    }


    /*
    Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
    g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
    ./paint_app.exe
    */