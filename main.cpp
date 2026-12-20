#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"
#include "Wordle.cpp"
#include "HomeScreen.cpp"

int main() {
    HomeScreen h = HomeScreen();
    h.CreateHomeScreen();

    return 0;
}
