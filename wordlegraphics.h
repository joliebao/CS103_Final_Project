#ifndef WORDLE_H
#define WORDLE_H

#include "raylib.h"
#include <string>
#include <vector>
#include "wordlegraphics.cpp"

using namespace std;

class Wordle {
private:
    static const int WORD_LENGTH = 5;
    static const int MAX_ATTEMPTS = 6;

    string answer;
    string currentGuess;

    vector<string> possible_words;
    vector<string> guesses;
    vector<vector<int>> results;

    vector<char> guess;
    vector<string> color_score {"", "", "", "", ""};

    bool gameOver;
    bool won;

    vector<vector<string>> frontendResults;

    Color backgroundColor;
    Color circleColor;

    Color correctColor;
    Color presentColor;
    Color absentColor;

    Color textColor;
public:
    Wordle();

    void RunGame();
    int WordsToList();
    void GetWords();
    string GetWord();
    void SubmitGuess();
    vector<string> CheckGuess();

    void InitializeFrontend();
    void UpdateFrontend();
    void SubmitFrontendGuess();

    void DrawGrid();
    void DrawKeyboard();
    void DrawMessage();
    void DrawFrontend();

    bool IsComplete() const;
    bool DidWin() const;

    void ResetFrontend();
};

#endif