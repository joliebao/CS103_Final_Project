#ifndef HOME_SCREEN_H
#define HOME_SCREEN_H

#include <memory>
#include <string>
#include <vector>

#include "raylib.h"

using namespace std;

class Wordle; 

class Screen {
    private:
        // HOMESCREEN FRONTEND
        int gamesPlayed = 0;
        int numWins = 0;
        int winPercent;

        bool enterPressed = true;

        string stringGamesPlayed;
        string stringNumWins;
        string stringWinPercent;

        vector<Rectangle> giftArea = {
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
        //vector<bool> giftClicked {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false};
        vector<bool> giftClicked {25, false}; // test if it works, if not uncomment top line

        // WORDLE FRONTEND
        enum class State { Idle, Playing, Revealing, Won, Lost, Error };
        enum class KeyAction { Letter, Enter, Delete };

        struct Key {
            Rectangle rect;
            string label;
            KeyAction action;
            char letter;  // only meaningful for KeyAction::Letter
        };

        void HandleKeyboardInput();
        void HandleMouseInput();
        void TypeLetter(char letter);
        void Backspace();
        void SubmitCurrentGuess();
        void FinishReveal();
        void ShowMessage(const string& text, double seconds);

        vector<Key> BuildKeyboard() const;
        void DrawBorder() const;
        void DrawHeader() const;
        void DrawGrid() const;
        void DrawToast() const;
        void DrawKeyboard() const;
        void DrawResultPanel() const;
        void DrawErrorScreen() const;

        // --- state ---
        unique_ptr<Wordle> game_;  // backend (unique_ptr: Wordle isn't assignable)
        State state_;
        int day_;
        bool won_;
        bool finished_;

        string current_;    // letters typed so far
        vector<string> submitted_;  // accepted guesses
        vector<vector<string>> scores_;     // "green"/"red"/"gray" per tile
        vector<string> keyStatus_;  // 26 entries shown on the keyboard
        vector<string> pendingKeyStatus_;  // applied after the flip

        double revealStart_;
        double shakeStart_;
        double inputUnlockTime_;  // ignores the click that opened this screen
        string message_;
        double messageUntil_;

    public:
        // HOMESCREEN FRONTEND
        void CreateHomeScreen();
        void GoToWordle();
        void CheckOffBox(int i);
        void HighlightBox(int i);

        // RESULT SCREEN FRONTEND
        void ResultScreen();
        void UpdateStats(bool wonGame);

        // WORDLE FRONTEND
        static constexpr int WORD_LENGTH = 5;
        static constexpr int MAX_ATTEMPTS = 6;

        Screen();
        ~Screen();
        Screen(const Screen&) = delete;
        Screen& operator=(const Screen&) = delete;

        // Begin a fresh puzzle for calendar day 1-25 (picks a random answer).
        void Start(int day);

        // Call once per frame: handles typing, clicks and animation timers.
        void Update();

        // Call once per frame between BeginDrawing()/EndDrawing().
        void Draw() const;

        // True once the player has finished (won or lost) AND pressed ENTER/Continue.
        // Also true if the word files could not be loaded and the player pressed ENTER.
        bool IsFinished() const { return finished_; }

        bool Won() const {
            return won_;
        }

        int GuessesUsed() const {
            return static_cast<int>(submitted_.size());
        }
        int Day() const {
            return day_;
        }
        string Answer() const;
};



#endif 