#include <algorithm>
#include <cctype>
#include "wordlegraphics.h"

using namespace std;

// Initializing the graphical game
void Wordle::InitializeFrontend() {
    currentGuess = "";
    gameOver = false;
    won = false;
    backgroundColor = {18, 18, 19, 255};
    circleColor = {255, 255, 255, 255};
    correctColor = GREEN;
    presentColor = GOLD;
    absentColor = LIGHTGREY;

    textColor = BLACK;

    guesses.clear();
    frontendResults.clear();

    if (possible_words.size() > 0) {
        GetWord();
    } else {
        gameOver = true;
    }
}

// Receives keyboard input
void Wordle::UpdateFrontend() {
    if (gameOver) {
        return;
    }

    int key = GetCharPressed();
    while (key > 0) {
        if (key >= 'a' && key <= 'z') {
            key = toupper(key);
        }
        if (key >= 'A' && key <= 'Z' && currentGuess.length() < WORD_LENGTH) {
            currentGuess += (char)key;
        }

        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !currentGuess.empty()) {
        currentGuess.pop_back();
    }

    if (IsKeyPressed(KEY_ENTER)) {
        if (currentGuess.length() == WORD_LENGTH) {
            SubmitFrontendGuess();
        }
    }
}

// Submits the player'=s guess to the original backend
void Wordle::SubmitFrontendGuess() {
    guesses.push_back(currentGuess);
    vector<string> feedback = CheckGuess();

    frontendResults.push_back(feedback);

    if (currentGuess == answer) {
        won = true;
        gameOver = true;
    } else if (guesses.size() >= MAX_ATTEMPTS) {
        gameOver = true;
    }

    currentGuess = "";
}

// Draws the six rows of the Wordle grid
void Wordle::DrawGrid() {
    int radius = 27;
    int spacing = 15;

    int totalWidth = WORD_LENGTH * (radius * 2) + (WORD_LENGTH - 1) * spacing;

    int startX = (GetScreenWidth() - totalWidth) / 2 + radius;
    int startY = 140;

    for (int row = 0; row < MAX_ATTEMPTS; row++) {
        for (int col = 0; col < WORD_LENGTH; col++) {


            int x = startX + col * (radius * 2 + spacing);
            int y = startY + row * (radius * 2 + spacing);

            Color color = circleColor;
            string letter = "";

            if (row < guesses.size()) {
                letter = string(1, guesses[row][col]);
                if (frontendResults[row][col] == "green") {
                    color = correctColor;
                } else if (frontendResults[row][col] == "red") {
                    color = presentColor;
                } else {
                    color = absentColor;
                }
            } else if (row == guesses.size() && col < currentGuess.length()) {
                letter = string(1, currentGuess[col]);
            }

            DrawCircle(x, y, radius, color);

            if (!letter.empty()) {
                int fontSize = 25;
                int textWidth = MeasureText(letter.c_str(), fontSize);
                DrawText(letter.c_str(), x - textWidth / 2, y - fontSize / 2, fontSize, BLACK);
            }
        }
    }
}

// Draws the keyboard
void Wordle::DrawKeyboard() {
    string rows[3] = {
        "QWERTYUIOP",
        "ASDFGHJKL",
        "ZXCVBNM"
    };

    int keyWidth = 42;
    int keyHeight = 40;
    int spacing = 5;

    int startY = 530;

    for (int row = 0; row < 3; row++) {
        int length = rows[row].length();
        int totalWidth = length * keyWidth + (length - 1) * spacing;
        int startX = (GetScreenWidth() - totalWidth) / 2;

        for (int col = 0; col < length; col++) {
            int x = startX + col * (keyWidth + spacing);
            int y = startY + row * (keyHeight + spacing);

            Rectangle key = {
                (float)x,
                (float)y,
                (float)keyWidth,
                (float)keyHeight
            };

            DrawRectangleRec(key, circleColor);
            string letter = string(1, rows[row][col]);

            int fontSize = 20;
            int textWidth = MeasureText(letter.c_str(), fontSize);

            DrawText(letter.c_str(), x + (keyWidth - textWidth) / 2, y + 10, fontSize, BLACK);
        }
    }
    DrawText("TYPE USING YOUR KEYBOARD", GetScreenWidth() / 2 - 130, 500, 18, LIGHTGRAY);
}

// Displays the game result
void Wordle::DrawMessage() {
    if (won) {
        DrawText("YOU GOT IT!", GetScreenWidth() / 2 - 100, 675, 30, GREEN);
    } else if (gameOver && !answer.empty()) {
        DrawText("GAME OVER!", GetScreenWidth() / 2 - 100, 675, 30, RED);
        string message = "The word was: " + answer;
        DrawText(message.c_str(), GetScreenWidth() / 2 - 100, 710, 20, RAYWHITE);
    }
}

// Draws the complete Wordle screen
void Wordle::DrawFrontend() {
    ClearBackground(backgroundColor);
    DrawText("WORDLE", GetScreenWidth() / 2 - 100, 45, 45, RAYWHITE);
    DrawGrid();
    if (!gameOver) {
        DrawKeyboard();
    }
    DrawMessage();
}

// Checks whether the game has ended
bool Wordle::IsComplete() const {
    return gameOver;
}

// Checks whether the player won
bool Wordle::DidWin() const {
    return won;
}

// Resets the game for another day
void Wordle::ResetFrontend() {
    currentGuess = "";
    gameOver = false;
    won = false;

    guesses.clear();
    frontendResults.clear();

    if (possible_words.size() > 0) {
        GetWord();
    } else {
        answer = "";
        gameOver = true;
    }
}
