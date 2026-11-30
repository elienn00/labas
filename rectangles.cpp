#include <iostream>
using std::cout;
using std::cin;

int main() {
    int amount;

struct Rectangle {
    int x;
    int y;
    int width;
    int height;
};
    const int SCREEN_WIDTH = 100;
    const int SCREEN_HEIGHT = 100;
    const int MAX_RECTANGLES = 100;
    Rectangle rectangles[MAX_RECTANGLES];
    
    char screen[SCREEN_HEIGHT][SCREEN_WIDTH];

for (int y = 0; y < SCREEN_HEIGHT; ++y) {
    for (int x = 0; x < SCREEN_WIDTH; ++x) {
        screen[y][x] = ' ';
    }
}
cout << "Enter the amount of rectangles (max is 100)\n";
cin >> amount;

if (amount < 1 || amount > MAX_RECTANGLES) {
    cout << "Invalid number of rectangles.";
    return 1;
}

for (int i = 0; i < amount; ++i) {
    while(true){
    cout << "Rectangle " << i + 1 << " (x y width height): ";
    cin >> rectangles[i].x >> rectangles[i].y >> rectangles[i].width >> rectangles[i].height;

    if (rectangles[i].x >= 0 &&
        rectangles[i].y >= 0 &&
        rectangles[i].width > 0 &&
        rectangles[i].height > 0 &&
        rectangles[i].width + rectangles[i].x <= SCREEN_WIDTH &&
        rectangles[i].height + rectangles[i].y <= SCREEN_HEIGHT) {

        break;
    }
    cout << "Invalid rectangle values.\n";
}
}

for (int i = 0; i < amount; ++i) {
        int x = rectangles[i].x;
        int y = rectangles[i].y;
        int width = rectangles[i].width;
        int height = rectangles[i].height;

        for (int row = y; row < y + height; ++row) {
            for (int column = x; column < x + width; ++column) {
                if (row == y ||
                    row == y + height - 1 ||
                    column == x ||
                    column == x + width - 1) {

                    if (row >= 0 && row < SCREEN_HEIGHT &&
                        column >= 0 && column < SCREEN_WIDTH) {
                        screen[row][column] = '#';
                    }
                }
            }
        }
    }

    for (int y = 0; y < SCREEN_HEIGHT; ++y) {
        for (int x = 0; x < SCREEN_WIDTH; ++x) {
                cout << screen[y][x];
        }
        cout << '\n';
}
return 0;
}