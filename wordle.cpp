#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "wordle.h"
using namespace std;

Wordle::Wordle(){
    WordsToList(); // open input file and put into a vector
    // GetWords(); // FOR TESTING IF VECTOR WAS FILLED
}

void Wordle::RunGame(){
    if (possible_words.size() > 0){
        cout << GetWord() << endl; // choose the specific word; remove the cout post testing
        while(currentGuess != answer && guesses.size() < MAX_ATTEMPTS) {
            SubmitGuess();
            // CheckGuess();
            break;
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
    srand(time(0));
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
        input.at(i) = toupper(input.at(i));
    }

    currentGuess = input;
    guesses.push_back(currentGuess);
}

vector<string> Wordle::CheckGuess(){
    for (int i = 0; i < WORD_LENGTH; i++){
        
    }
    return color_score; // will tell the UI that 
}