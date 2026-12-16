#include <iostream>
#include <vector>
#include "raylib.h"

using namespace std;

class HomeScreen {
   public:
       //HomeScreen();
       void CreateHomeScreen();
       void GoToWordle();
       void CheckOffBox(int i);
       void HighlightBox(int i);
       void ResultScreen();


   private:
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


       // TODO: fix this 25 items, and make all false using shorthand
       // creating a size 25 vector filled with false bools --> will update to true if an item clicked
       // if true, then the user can't click that gift again
       vector<bool> giftClicked {25, false};
       // vector<bool> giftClicked = {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false};
};


/* HomeScreen::HomeScreen() {
   vector<Rectangle> giftArea = {
       {35, 78, 125, 110},
       {180, 75, 115, 122},
       {310, 92, 90, 124},
       {418, 70, 125, 124},
       {565, 80, 110, 120}
   };


   vector<bool> giftClicked(25, false);
} */


void HomeScreen::CreateHomeScreen() {
   InitWindow(1440, 745, "homescreen");
   SetTargetFPS(30);


   // 2 photos, one for home screen, one for checked box
   Texture2D homePhoto = LoadTexture("homescreen.jpg");
   Texture2D checkPhoto = LoadTexture("check.jpg");


   while (!WindowShouldClose()) {
       BeginDrawing();
       ClearBackground(BLACK);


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


       EndDrawing();


   }


   UnloadTexture(homePhoto);
   UnloadTexture(checkPhoto);
   CloseWindow();
}


void HomeScreen::GoToWordle() {


   for (int i = 0; i < 25; ++i) {
      
       // draws associated rectangle if mouse is over that rectangle
       if (CheckCollisionPointRec(GetMousePosition(), giftArea.at(i))) {
           HighlightBox(i);


           // once box clicked, sends to wordle screen
           if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !giftClicked.at(i)) {
          
               // TODO: WordleFunction at the i position
               cout << "Gift " << i + 1 << endl;
              
               CheckOffBox(i);
              
               break;
           }
       }
  
   }


}


void HomeScreen::CheckOffBox(int i) {
   giftClicked.at(i) = true;


}


void HomeScreen::HighlightBox(int i) {
   DrawRectangleLinesEx(giftArea.at(i), 3, MAROON);
}


void HomeScreen::ResultScreen() {


}

