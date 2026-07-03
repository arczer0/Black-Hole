#include <iostream>
#include <cmath>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int WIDTH = 100;
const int HEIGHT = 35;

const double PI = 3.14159265358979323846;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif
}

void hideCursor() {
#ifndef _WIN32
    cout << "\033[?25l";
#endif
}

void showCursor() {
#ifndef _WIN32
    cout << "\033[?25h";
#endif
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    hideCursor();

    double time = 0.0;

    while (true) {
        string frame;

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                double dx = x - WIDTH / 2.0;
                double dy = (y - HEIGHT / 2.0) * 2.0;

                double distance = sqrt(dx * dx + dy * dy);
                double angle = atan2(dy, dx);

                double eventHorizon = 5.5;
                double outerLimit = 45.0;

                if (distance < eventHorizon) {
                    frame += ' ';
                    continue;
                }

                if (distance > outerLimit) {
                    frame += ' ';
                    continue;
                }

                double swirl = angle + distance * 0.22 - time * 2.5;
                double spiral = sin(swirl * 4.0);

                double gravityFalloff = 1.0 - (distance / outerLimit);
                double flicker = sin(time * 8.0 + distance * 0.7) * 0.25;

                double intensity = spiral + gravityFalloff + flicker;

                if (intensity > 0.95) {
                    frame += '0';
                } else if (intensity > 0.65) {
                    frame += '.';
                } else {
                    frame += ' ';
                }
            }

            frame += '\n';
        }

        clearScreen();
        cout << frame;

        time += 0.07;

        #ifdef _WIN32
        Sleep(35);
        #else
        usleep(35000);
        #endif
    }

    showCursor();
    return 0;
}