#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "wordle.h"
using namespace std;

Wordle::Wordle(){
    guesses.clear();
    WordsToList(); // open input file and put into a vector
    // GetWords(); // FOR TESTING IF VECTOR WAS FILLED
}

void Wordle::RunGame(){
    if (possible_words.size() > 0){
        // cout << GetWord() << endl; // choose the specific word; remove the cout post testing
        GetWord();
        while (currentGuess != answer && guesses.size() < MAX_ATTEMPTS) {
            SubmitGuess();
            CheckGuess();
        }  
        if (currentGuess == answer) {
            cout << "\nYou Win" << endl;
            cout << "You won in: " << guesses.size() << "/" << MAX_ATTEMPTS << endl;
        } else if (guesses.size() == MAX_ATTEMPTS) {
            cout << "\nYou Lost" << endl;
            cout << "The answer was: " << answer << endl;
        }
    }
}

int Wordle::WordsToList(){ // gets words from the txt file into a vector
    ifstream inFS;
    string word;
    
    inFS.open("words.txt");
    if (!inFS.is_open()) {
        cout << "Could not open file." << endl;
        return 1;
    }
    while (!inFS.fail()) {
        inFS >> word;
        possible_words.push_back(word);
    }
    inFS.close();

    return 0;
} 

// Prints out all the possible words in the vector (for testing purposes)
void Wordle::GetWords(){
    for (int i = 0 ; i < possible_words.size(); i++){
        cout << possible_words.at(i) << endl;
    }
}

// Chooses a word from the vector and removes it from the vector
string Wordle::GetWord(){ 
    srand(time(0)); // current time is seed
    int random = rand() % possible_words.size();
    answer = possible_words.at(random);

    // 12/11/26 11:38 AM - used this resource for erase https://www.geeksforgeeks.org/cpp/vector-erase-in-cpp-stl/
    possible_words.erase(possible_words.begin() + random);

    return answer;
}

void Wordle::SubmitGuess(){
    string input;
    cin >> input;
    while (input.length() > WORD_LENGTH || input.length() < WORD_LENGTH){
        if (input.length() > WORD_LENGTH){
            cout << "Word is too long" << endl; // on the UI it won't print, it will just stop showing up on the screen at 5 letters
        } else {
            cout << "Word is too short" << endl;
        }
        cin >> input;
    }
    for (int i = 0; i < input.size(); i++){ // Make all letters caps
        // 12/11/26 12:32 AM - used this resource https://www.geeksforgeeks.org/cpp/toupper-in-cpp/
        input.at(i) = toupper(input.at(i));
    }

    currentGuess = input;
    guesses.push_back(currentGuess);
}

vector<string> Wordle::CheckGuess(){
    // First Check - determines the initial color of the letter based on the answer
    // green = correct place, red = in word, different place, white = not in word
    for (int i = 0; i < WORD_LENGTH; i++){
        if (answer.at(i) == currentGuess.at(i)){
            color_score.at(i) = "green"; // if matches
        } else {
            color_score.at(i) = "white"; // if not in word at all
            for (int j = 0; j < WORD_LENGTH; j++){
                if (currentGuess.at(i) == answer.at(j)){
                    color_score.at(i) = "red"; // if in word but not at that index
                }
            }
        }
    }

    /*  Second Check - if two of the letters in guess are the same and only one of them is in the actual word,
        change this conditional so that if one is green, change the one not green to white
        or if both aren't the green placement, change the later instance of the letter to white */
    for (int i = 0; i < WORD_LENGTH - 1; i++){
        for (int j = i + 1; j < WORD_LENGTH; j++) {
            string sol = answer; 
            char letter = currentGuess.at(i);
            
            if ((currentGuess.at(i) == currentGuess.at(j)) && (sol.find(letter) != string::npos)){  // if same letter in guess
                sol.at(answer.find(letter)) = '-'; // replace first instance of letter with '-'

                if (sol.find(letter) == string::npos){ // check if any repeats in local copy of answer
                    if (color_score.at(i) == "green" || (color_score.at(i) == "red" && color_score.at(j) == "red")){
                        color_score.at(j) = "white";
                    } else if (color_score.at(j) == "green") {
                        color_score.at(i) = "white";
                    }
                }
            }
        }
    }

    for (int i = 0; i < color_score.size(); i++){
        cout << color_score.at(i) << ", ";
    }
    cout << endl;

    return color_score; // will tell the UI the colors
}