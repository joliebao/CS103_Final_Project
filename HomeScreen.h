#ifndef HOME_SCREEN_H
#define HOME_SCREEN_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "raylib.h"

using namespace std;

class HomeScreen {
    public:
        // HOMESCREEN FRONTEND
        void CreateHomeScreen();
        void GoToWordle();
        void CheckOffBox(int i);
        void HighlightBox(int i);

        // RESULT SCREEN FRONTEND
        void ResultScreen();
        void UpdateStats(bool wonGame);
    private:
        int gamesPlayed = 0;
        int numWins = 0;
        int winPercent;

        bool enterPressed = true;

        string stringGamesPlayed;
        string stringNumWins;
        string stringWinPercent;

        vector<Rectangle> giftArea = { // dimensions of each gift to make invisible rectangles for when user clicks gift
            // 1
            {35, 78, 115, 122},
            {180, 75, 115, 122},
            {305, 92, 105, 122},
            {428, 80, 115, 122},
            {565, 80, 115, 122},

            // 2
            {35, 228, 115, 112},
            {170, 225, 95, 102},
            {275, 242, 125, 92},
            {418, 220, 115, 122},
            {540, 230, 115, 112},

            // 3
            {35, 358, 115, 112},
            {170, 355, 95, 102},
            {305, 362, 95, 132},
            {418, 350, 115, 122},
            {540, 360, 115, 112},

            // 4
            {35, 478, 115, 122},
            {180, 475, 115, 122},
            {305, 492, 105, 122},
            {428, 480, 115, 122},
            {565, 480, 115, 122},

            // 5
            {35, 628, 115, 112},
            {170, 625, 95, 102},
            {275, 642, 125, 92},
            {418, 620, 115, 122},
            {540, 630, 115, 112}
        };

        // creating a size 25 vector filled with false bools --> will update to true if an item clicked
        // if true, then the user can't click that gift again
        vector<bool> giftClicked = vector<bool> (25, false);

        /* format of above vector created with use of Gemini on 12/19 at 4:30 pm
        because previously put a vector with 25 falses manually
        this gave a cleaner look */
};

#endif