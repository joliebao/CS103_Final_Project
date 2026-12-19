#include <iostream>
#include <string>
#include <vector>

#include <algorithm>
#include <cctype>
#include <cmath>

#include "raylib.h"
#include "Screen.h"
#include <algorithm>
#include <cctype>
#include "Wordle.cpp"

using namespace std;

// (1) COMBINE WITH WORDLE.CPP FUNCTIONS; NEED TO FIGURE OUT THE POINTERS AND ADDITIONAL FUNCTIONS CAMI USED BEFORE
// (2) COMBINE THE HOMESCREEN AND WORDLE SCREEN SO THAT ONLY ONE SCREEN IS RUNNING AT A TIME

namespace {
    const Color kBackground = {250, 246, 238, 255};
    const Color kGreen = {46, 125, 50, 255};    // backend "green": right letter, right spot
    const Color kRed = {178, 34, 34, 255};    // backend "red":   in the word, wrong spot
    const Color kGray = {120, 124, 126, 255};  // backend "gray":  not in the word
    const Color kEmptyEdge = {211, 214, 218, 255};
    const Color kTypedEdge = {135, 138, 140, 255};
    const Color kKeyIdle = {216, 219, 222, 255};
    const Color kInk = {30, 30, 30, 255};
    const Color kWhite = {255, 255, 255, 255};

    const float kDesignHeight = 745.0f;  // HomeScreen window is 1440 x 745
    const float kFlipDelay = 0.28f;   // seconds between tiles flipping
    const float kFlipTime = 0.50f;   // seconds for one tile to flip
    const float kShakeTime = 0.40f;

// Map a backend colour word to a raylib colour.
Color ColorFor(const string& name) {
    if (name == "green") return kGreen;
    if (name == "red")   return kRed;
    if (name == "gray")  return kGray;
    return kKeyIdle;  // "white" / unknown
}

// All sizes are computed from the window height so it still fits if the
// window size changes.
struct Layout {
    float s, cx;
    float tile, gap, gridX, gridY, gridH;
    float kbTop, keyH, keyW, wideW, keyGap;
};

Layout MakeLayout() {
    Layout L;
    L.s = GetScreenHeight() / kDesignHeight;
    L.cx = GetScreenWidth() / 2.0f;
    L.tile = 58 * L.s;
    L.gap = 6 * L.s;
    float gridW = Screen::WORD_LENGTH * L.tile + (Screen::WORD_LENGTH - 1) * L.gap;
    L.gridX = L.cx - gridW / 2;
    L.gridY = 80 * L.s;
    L.gridH = Screen::MAX_ATTEMPTS * L.tile + (Screen::MAX_ATTEMPTS - 1) * L.gap;
    L.kbTop = 510 * L.s;
    L.keyH = 54 * L.s;
    L.keyW = 50 * L.s;
    L.wideW = 80 * L.s;
    L.keyGap = 6 * L.s;
    return L;
}

Rectangle ResultPanelRect(const Layout& L) {
    return {L.cx - 280 * L.s, L.kbTop, 560 * L.s, 170 * L.s};
}

Rectangle ContinueRect(const Layout& L) {
    Rectangle p = ResultPanelRect(L);
    return {p.x + p.width / 2 - 130 * L.s, p.y + p.height - 56 * L.s, 260 * L.s, 40 * L.s};
}

void DrawCentered(const string& text, float cx, float y, int fontSize, Color c) {
    int w = MeasureText(text.c_str(), fontSize);
    DrawText(text.c_str(), static_cast<int>(cx - w / 2.0f), static_cast<int>(y), fontSize, c);
}

// A tile whose height can be squashed (scaleY) for the flip animation.
void DrawTile(Rectangle r, float scaleY, Color edge, Color fill, Color ink,
    char letter, int fontSize, float edgeThickness) {
    float h = r.height * scaleY;
    r.y += (r.height - h) / 2;
    r.height = h;
    DrawRectangleRec(r, edge);
    if (h > 2 * edgeThickness) {
        DrawRectangleRec({r.x + edgeThickness, r.y + edgeThickness, r.width - 2 * edgeThickness, h - 2 * edgeThickness}, fill);
    }
    if (letter != 0 && scaleY > 0.6f) {
        string t(1, letter);
        int w = MeasureText(t.c_str(), fontSize);
        DrawText(t.c_str(), static_cast<int>(r.x + (r.width - w) / 2.0f), static_cast<int>(r.y + (h - fontSize) / 2.0f), fontSize, ink);
    }
}

// ENTER / BACKSPACE taps, read from raylib's key queue so that a quick tap is
// never missed (IsKeyPressed() can miss a tap shorter than one frame, which
struct KeyTaps {
    bool enter = false;
    int  backspaces = 0;
};

KeyTaps PollKeyTaps() {
    KeyTaps t;
    int key;
    while ((key = GetKeyPressed()) != 0) {
        if (key == KEY_ENTER || key == KEY_KP_ENTER) t.enter = true;
        else if (key == KEY_BACKSPACE)               ++t.backspaces;
    }
    // Holding BACKSPACE: raylib reports the auto-repeats separately.
    if (IsKeyPressedRepeat(KEY_BACKSPACE)) ++t.backspaces;
    return t;
}

// ==================================================================
// Constructor/Destructor
// =================================================================

Screen::Screen(): state_(State::Idle), day_(0), won_(false), finished_(false),
    keyStatus_(26, "white"), pendingKeyStatus_(26, "white"),
    revealStart_(-100), shakeStart_(-100), inputUnlockTime_(0), messageUntil_(0) {
    }

Screen::~Screen() = default;  // here so Wordle is a complete type

// ==================================================================
// Homescreen
// =================================================================

void Screen::CreateHomeScreen() {
    InitWindow(1440, 745, "homescreen");
    SetTargetFPS(30);

    // 2 photos, one for home screen, one for checked box
    Texture2D homePhoto = LoadTexture("homescreen.jpg");
    Texture2D checkPhoto = LoadTexture("check.jpg");

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        if (enterPressed) {
            Rectangle source = { 0, 0, (float)homePhoto.width, (float)homePhoto.height };
            Rectangle dest   = { 0, 0, 1440, 745 };

            // creating predrawn advent calender screen
            DrawTexturePro(homePhoto, source, dest, {0, 0}, 0.0f, WHITE);

            // once a user clicks a box/gift, sends user to associated wordle
            GoToWordle();

            // for whatever position in vector that turns to true when clicked, will create an "x" over that box so it notifies user already clicked
            for (int i = 0; i < 25; ++i) {
                if (giftClicked.at(i)) {
                    Rectangle source1 = { 0, 0, (float)checkPhoto.width, (float)checkPhoto.height };
                    Rectangle dest1   = giftArea.at(i);

                    DrawTexturePro(checkPhoto, source1, dest1, {0, 0}, 0.0f, WHITE);
                }
            }
        }
        else {
            ResultScreen();
        }
        EndDrawing();
   }

   UnloadTexture(homePhoto);
   UnloadTexture(checkPhoto);
   CloseWindow();
}

void Screen::GoToWordle() {
    for (int i = 0; i < 25; ++i) {
        // draws associated rectangle if mouse is over that rectangle
        if (CheckCollisionPointRec(GetMousePosition(), giftArea.at(i))) {
            HighlightBox(i);

            // once box clicked, sends to wordle screen
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !giftClicked.at(i)) {
                Start(i+1);

                Update();

                BeginDrawing();
                Draw();
                EndDrawing();

                // // TODO: WordleFunction at the i position
                // cout << "Gift " << i + 1 << endl;

                // TODO: if they win the wordle function then the bool is true
                bool winGamePlaceholder = true;
                UpdateStats(winGamePlaceholder);
                
                CheckOffBox(i);
                enterPressed = false;
                
                break;
            }
        }
    }
}

void Screen::CheckOffBox(int i) {
    giftClicked.at(i) = true;
}

void Screen::HighlightBox(int i) {
    DrawRectangleLinesEx(giftArea.at(i), 3, MAROON);
}

void Screen::UpdateStats(bool wonGame){
    gamesPlayed++;  

    if (wonGame) {
        numWins++;
    }

    winPercent = ( (numWins * 1.0) / (gamesPlayed * 1.0) ) * 100.0;
}

// ==================================================================
// Result Screen
// =================================================================

void Screen::ResultScreen(){
    ClearBackground(WHITE);

    stringGamesPlayed = to_string(gamesPlayed);
    stringNumWins = to_string(numWins);
    stringWinPercent = to_string(winPercent) + "%";

    DrawText("Statistics ", 300, 200, 70, BLACK);

    DrawText("Games Played: ", 300, 300, 50, BLACK); // add wordle num
    DrawText(stringGamesPlayed.c_str(), 800, 300, 50, BLACK);

    DrawText("Number of Wins: ", 300, 350, 50, BLACK);
    DrawText(stringNumWins.c_str(), 800, 350, 50, BLACK);

    DrawText("Win Percentage: ", 300, 400, 50, BLACK);
    DrawText(stringWinPercent.c_str(), 800, 400, 50, BLACK);

    DrawText("Please click ENTER to return to the home screen", 200, 550, 40, DARKGRAY);
    if (IsKeyPressed(KEY_ENTER)) {
        enterPressed = true;
    }

    for (int i = 1; i < 24; ++i) {
        int x = i * 10;

        DrawCircle(x + (x * 5), 0, 30, MAROON);
        DrawCircle(x + (x * 5), 745, 30, MAROON);
    }

    for (int i = 1; i < 12; ++i) {
        int y = i * 10;

        DrawCircle(0, y + (y * 5), 30, DARKGREEN);
        DrawCircle(1440, y + (y * 5), 30, DARKGREEN);
    }
}

// ==================================================================
// game start
// =================================================================

// Begin a fresh puzzle for calendar day 1-25 (picks a random answer).
void Screen::Start(int day){
    day_ = day;
    won_ = false;
    finished_ = false;
    current_.clear();
    submitted_.clear();
    scores_.clear();
    keyStatus_.assign(26, "white");
    pendingKeyStatus_ = keyStatus_;
    message_.clear();
    messageUntil_ = 0;
    revealStart_ = shakeStart_ = -100;
    inputUnlockTime_ = GetTime() + 0.2;  // ignore the click that opened this screen

    game_ = make_unique<Wordle>();  // fresh backend: new alphabet/guesses/answer
    if (!game_->GameEnded()) { // wordle commands 
        state_ = State::Error;
        return;
    }
    game_->GetWord();  // picks the random answer (uses rand())
    state_ = State::Playing;
}

// =====================================================================
// Update
// =====================================================================

// Call once per frame: handles typing, clicks and animation timers.
void Screen::Update(){
    if (state_ == State::Idle) return;

    if (GetTime() < inputUnlockTime_) {
        while (GetCharPressed() > 0) {}  // drop anything typed during the lock
        while (GetKeyPressed() > 0) {}   // ...including stale ENTER/BACKSPACE presses
        return;
    }

    switch (state_) {
        case State::Error:
            if (PollKeyTaps().enter) finished_ = true;
            break;

        case State::Revealing: {
            double total = kFlipDelay * (WORD_LENGTH - 1) + kFlipTime + 0.15;
            if (GetTime() - revealStart_ >= total) FinishReveal();
            while (GetCharPressed() > 0) {}  // no typing during the flip
            while (GetKeyPressed() > 0) {}
            break;
        }

        case State::Won:
        case State::Lost: {
            while (GetCharPressed() > 0) {}
            Layout L = MakeLayout();
            bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                            CheckCollisionPointRec(GetMousePosition(), ContinueRect(L));
            if (PollKeyTaps().enter || clicked) finished_ = true;
            break;
        }

        case State::Playing:
            HandleKeyboardInput();
            HandleMouseInput();
            break;

        default:
            break;
    }
}

void Screen::HandleKeyboardInput() {
    int ch;
    while ((ch = GetCharPressed()) > 0) {
        if (ch < 128 && isalpha(ch)) TypeLetter(static_cast<char>(toupper(ch)));
    }
    KeyTaps taps = PollKeyTaps();
    for (int i = 0; i < taps.backspaces; ++i) Backspace();
    if (taps.enter) SubmitCurrentGuess();
}

void Screen::HandleMouseInput() {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;
    Vector2 m = GetMousePosition();
    for (const Key& k : BuildKeyboard()) {
        if (!CheckCollisionPointRec(m, k.rect)) continue;
        if (k.action == KeyAction::Letter)      TypeLetter(k.letter);
        else if (k.action == KeyAction::Delete) Backspace();
        else                                    SubmitCurrentGuess();
        break;
    }
}

void Screen::TypeLetter(char letter) {
    if (static_cast<int>(current_.size()) < WORD_LENGTH) current_ += letter;  // stops at 5
}

void Screen::Backspace() {
    if (!current_.empty()) current_.pop_back();
}

void Screen::ShowMessage(const string& text, double seconds) {
    message_ = text;
    messageUntil_ = GetTime() + seconds;
}

void Screen::SubmitCurrentGuess() {
    if (!game_->CheckGuessLen(current_)) {
        shakeStart_ = GetTime();
        ShowMessage("Not enough letters", 1.5);
        return;
    }
    if (!(game_->CheckGuessIsWord(current_) || current_ == game_->GetAnswer())) {
        shakeStart_ = GetTime();
        ShowMessage("Not in word list", 1.5);
        return;
    }

    game_->SubmitGuess(current_);                          // backend records the guess
    vector<string> colors = game_->CheckGuess();        // backend scores it
    pendingKeyStatus_ = game_->AlphabetsAccessed();     // backend keyboard colours

    submitted_.push_back(current_);
    scores_.push_back(colors);
    current_.clear();
    revealStart_ = GetTime();
    state_ = State::Revealing;
}

void Screen::FinishReveal() {
    keyStatus_ = pendingKeyStatus_;  // keyboard colours appear only after the flip
    if (submitted_.back() == game_->GetAnswer()) {
        won_ = true;
        state_ = State::Won;
    } else if (GuessesUsed() >= MAX_ATTEMPTS) {
        state_ = State::Lost;
    } else {
        state_ = State::Playing;
    }
}

// =====================================================================
// Draw
// =====================================================================

// Call once per frame between BeginDrawing()/EndDrawing().
void Screen::Draw() const{
    ClearBackground(kBackground);
    DrawBorder();
    if (state_ == State::Idle) return;

    if (state_ == State::Error) {
        DrawErrorScreen();
        return;
    }

    DrawHeader();
    DrawGrid();
    DrawToast();
    if (state_ == State::Won || state_ == State::Lost) DrawResultPanel();
    else DrawKeyboard();
}

// Same ornament style as HomeScreen::ResultScreen (maroon top/bottom, green sides).
void Screen::DrawBorder() const {
   int w = GetScreenWidth(), h = GetScreenHeight();
   for (int x = 60; x < w; x += 60) {
       DrawCircle(x, 0, 30, MAROON);
       DrawCircle(x, h, 30, MAROON);
   }
   for (int y = 60; y < h; y += 60) {
       DrawCircle(0, y, 30, DARKGREEN);
       DrawCircle(w, y, 30, DARKGREEN);
   }
}

void Screen::DrawHeader() const {
   Layout L = MakeLayout();
   DrawCentered("Advent Wordle  -  Day " + to_string(day_), L.cx, 22 * L.s,
                static_cast<int>(40 * L.s), DARKGREEN);
}

void Screen::DrawGrid() const {
    Layout L = MakeLayout();
    double now = GetTime();
    int fontSize = static_cast<int>(34 * L.s);
    float edge = max(2.0f, 2 * L.s);
    int rows = MAX_ATTEMPTS;
    int submittedCount = static_cast<int>(submitted_.size());

    for (int r = 0; r < rows; ++r) {
        float y = L.gridY + r * (L.tile + L.gap);

        // Shake the row being typed when a guess is rejected.
        float dx = 0;
        double shakeAge = now - shakeStart_;
        if (r == submittedCount && shakeAge >= 0 && shakeAge < kShakeTime) {
            dx = static_cast<float>(sin(shakeAge * 60.0) * 8 * L.s * (1 - shakeAge / kShakeTime));
        }

        for (int c = 0; c < WORD_LENGTH; ++c) {
            Rectangle rect = {L.gridX + c * (L.tile + L.gap) + dx, y, L.tile, L.tile};

            if (r < submittedCount) {
                char letter = submitted_[r][c];
                Color tileColor = ColorFor(scores_[r][c]);
                float scaleY = 1.0f;
                bool showColor = true;

                if (state_ == State::Revealing && r == submittedCount - 1) {
                    double p = (now - revealStart_ - c * kFlipDelay) / kFlipTime;
                    p = min(1.0, max(0.0, p));
                    if (p < 0.5) { showColor = false; scaleY = static_cast<float>(1 - 2 * p); }
                    else         { scaleY = static_cast<float>(2 * p - 1); }
                }

                if (showColor) DrawTile(rect, scaleY, tileColor, tileColor, kWhite, letter, fontSize, edge);
                else           DrawTile(rect, scaleY, kTypedEdge, kWhite, kInk, letter, fontSize, edge);

            } else if (r == submittedCount && c < static_cast<int>(current_.size())) {
                DrawTile(rect, 1.0f, kTypedEdge, kWhite, kInk, current_[c], fontSize, edge);
            } else {
                DrawTile(rect, 1.0f, kEmptyEdge, kWhite, kInk, 0, fontSize, edge);
            }
        }
    }
}

void Screen::DrawToast() const {
   if (GetTime() >= messageUntil_ || message_.empty()) return;
   Layout L = MakeLayout();
   int fs = static_cast<int>(22 * L.s);
   int w = MeasureText(message_.c_str(), fs);
   float padX = 16 * L.s, padY = 8 * L.s;
   Rectangle box = {L.cx - w / 2.0f - padX, L.gridY + L.gridH + 12 * L.s,
                    w + 2 * padX, fs + 2 * padY};
   DrawRectangleRounded(box, 0.4f, 8, kInk);
   DrawText(message_.c_str(), static_cast<int>(box.x + padX), static_cast<int>(box.y + padY), fs, kWhite);
}

vector<Screen::Key> Screen::BuildKeyboard() const {
   Layout L = MakeLayout();
   const char* rowLetters[3] = {"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"};
   vector<Key> keys;

   for (int r = 0; r < 3; ++r) {
       vector<Key> row;
       if (r == 2) row.push_back({{0, 0, L.wideW, L.keyH}, "ENTER", KeyAction::Enter, 0});
       for (const char* p = rowLetters[r]; *p; ++p) {
           row.push_back({{0, 0, L.keyW, L.keyH}, string(1, *p), KeyAction::Letter, *p});
       }
       if (r == 2) row.push_back({{0, 0, L.wideW, L.keyH}, "DEL", KeyAction::Delete, 0});


       float total = L.keyGap * (row.size() - 1);
       for (const Key& k : row) total += k.rect.width;
       float x = L.cx - total / 2;
       float y = L.kbTop + r * (L.keyH + L.keyGap);
       for (Key& k : row) {
           k.rect.x = x;
           k.rect.y = y;
           x += k.rect.width + L.keyGap;
           keys.push_back(k);
       }
   }
   return keys;
}

void Screen::DrawKeyboard() const {
    Layout L = MakeLayout();
    int fs = static_cast<int>(20 * L.s);
    for (const Key& k : BuildKeyboard()) {
        Color fill = kKeyIdle, ink = kInk;
        if (k.action == KeyAction::Letter) {
            const string& status = keyStatus_[k.letter - 'A'];
            if (status != "white") { fill = ColorFor(status); ink = kWhite; }
        }
        DrawRectangleRounded(k.rect, 0.2f, 6, fill);
        int w = MeasureText(k.label.c_str(), fs);
        DrawText(k.label.c_str(), static_cast<int>(k.rect.x + (k.rect.width - w) / 2.0f),
        static_cast<int>(k.rect.y + (k.rect.height - fs) / 2.0f), fs, ink);
    }
}

void Screen::DrawResultPanel() const {
    Layout L = MakeLayout();
    Rectangle panel = ResultPanelRect(L);
    DrawRectangleRounded(panel, 0.08f, 8, kWhite);

    static const char* praise[MAX_ATTEMPTS] = {"Genius!", "Magnificent!", "Impressive!",
                                                "Splendid!", "Great!", "Phew!"};
    string headline, detail;
    if (state_ == State::Won) {
        headline = praise[min(GuessesUsed(), MAX_ATTEMPTS) - 1];
        detail = "Solved in " + to_string(GuessesUsed()) + "/" + to_string(MAX_ATTEMPTS);
    } else {
        headline = "Out of guesses!";
        detail = "The word was " + Answer();
    }
    Color headColor = (state_ == State::Won) ? kGreen : kRed;
    DrawCentered(headline, L.cx, panel.y + 16 * L.s, static_cast<int>(42 * L.s), headColor);
    DrawCentered(detail,   L.cx, panel.y + 70 * L.s, static_cast<int>(28 * L.s), kInk);

    Rectangle btn = ContinueRect(L);
    bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
    DrawRectangleRounded(btn, 0.3f, 8, hover ? MAROON : kRed);
    DrawCentered("Continue (ENTER)", L.cx, btn.y + (btn.height - 22 * L.s) / 2,
    static_cast<int>(22 * L.s), kWhite);
}

void Screen::DrawErrorScreen() const {
    Layout L = MakeLayout();
    DrawCentered("Couldn't load the word lists", L.cx, 260 * L.s, static_cast<int>(44 * L.s), kRed);
    DrawCentered("words.txt / allowedwords.txt must be in the folder you run the program from.",
    L.cx, 330 * L.s, static_cast<int>(24 * L.s), kInk);
    DrawCentered("Press ENTER to go back", L.cx, 380 * L.s, static_cast<int>(24 * L.s), DARKGRAY);
}