#ifndef WORDLE_H
#define WORDLE_H
#include <string>
#include <vector>
using namespace std;

class Wordle {
    private:
        static const int WORD_LENGTH = 5;
        static const int MAX_ATTEMPTS = 6;
        string answer;
        string currentGuess;

        vector<string> possible_words;
        vector<string> guesses; // keeps track of the 6 guesses
        vector<vector<int>> results; // results
        vector<char> guess; // for each letter of player's guess
        vector<string> color_score {"", "", "", "", ""}; // to match with the guess letters

        bool gameOver;
        bool won;
    public:
        Wordle(); // constructor will combine all the functionality in one
        void RunGame(); // one game of wordle
        int WordsToList(); // gets words from the txt file into a vector
        void GetWords();
        string GetWord(); // chooses a word from the txt file
        void SubmitGuess();
        vector<string> CheckGuess(); // returns the resulting colors
};

#endif