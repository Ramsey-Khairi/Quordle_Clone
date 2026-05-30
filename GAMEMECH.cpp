#include "GAMEMECH.h"
#include <string>
#include <cctype>
#include <algorithm>
#include <iostream>
#include<fstream>

using namespace std;

QUORDLE::QUORDLE()
{
    CorrectSpots = {"-----", "-----", "-----", "-----"};
    WordSolved = {false, false, false, false};
    WordsGuessed = 0;
    NumGuesses = 0;
    Finished = false;

    for (int i = 0; i < 4; i++)
    {
        string NewWord = RandomWordGenerator();
        WordList.push_back(NewWord);
    }

    WrongSpots.assign(WordList.size(), vector<char>());
    WrongLetters.assign(WordList.size(), vector<char>());
}


bool QUORDLE::Fail()
{
    // If they haven't guessed it and are out of tries
    return (WordsGuessed != WordList.size() && NumGuesses >= 8);
}

bool QUORDLE::Complete()
{
    // If they guessed the word
    return (WordsGuessed == WordList.size());
}

void QUORDLE::PrintText()
{
    for (int W = 0; W < CorrectSpots.size(); W++)
    {
        cout << W + 1 << ". " << CorrectSpots[W];
        cout << " | Incorrect Placements: ";
        for (char c : WrongSpots[W]) cout << c << " ";
        cout << " | Incorrect Letters: ";
        for (char c : WrongLetters[W]) cout << c << " ";
        cout << endl;   
    }
}

void QUORDLE::Compare(string Input)
{
    
    for (int W = 0; W < WordList.size(); W++)
    {
        //If the word has been solved already, skip it
        if (WordSolved[W])
        {
            continue;
        }

        int CorrectLetters = 0;
    
        //------------------------------------GREEN------------------------------------------------
        //check for greens in each letter of each word. one word at a time
        for (int i = 0; i < 5; i++)
        {
            //check for matches in word "W"
            if (Input[i] == WordList[W][i])
            {
                //Update the Hidden Word
                CorrectSpots[W][i] = Input[i];
                
                //Update the wrong letters
                char CorrectLetter = CorrectSpots[W][i];
                if (CorrectLetter != '-')
                {
                    auto WasYellow = std::find(WrongSpots[W].begin(),WrongSpots[W].end(), CorrectLetter);
                    if (WasYellow != WrongSpots[W].end()) {WrongSpots[W].erase(WasYellow);}
                }
                
                CorrectLetters++;
            }
            
            //If the guessed word is correct, increment WordsGuessed, and clear the UI     
            if (CorrectLetters == 5) 
            {
                WordsGuessed++;
                WordSolved[W] = true;
                WrongSpots[W].clear();
                WrongLetters[W].clear();
            }
        }
        
        //--------------------------------YELLOW-------------------------------------------------------
        //check for yellows in each letter of each word. one word at a time
        for (int i = 0; i < 5; i++)
        {
            char CurrentLetter = Input[i];
            //check if the letter doesn't match the placement correct but it is in the word 
            if (Input[i] != WordList[W][i] && WordList[W].find(CurrentLetter) != string::npos)
            {
                // Only add if not already in CorrectSpots and not already in WrongSpots
                if (CorrectSpots[W].find(CurrentLetter) == string::npos && 
                    std::find(WrongSpots[W].begin(), WrongSpots[W].end(), CurrentLetter) == WrongSpots[W].end())
                {
                    WrongSpots[W].push_back(CurrentLetter);
                }
            }
        }
        
        //----------------------------GREY----------------------------------------------------------------
        //Add all the wrong letters into their vector
        for (int i = 0; i < 5; i++)
        {
            char CurrentLetter = Input[i];
            if (WordList[W].find(CurrentLetter) == string::npos)
            {
                // Only add if not already in CorrectSpots and not already in WrongSpots
                if (CorrectSpots[W].find(CurrentLetter) == string::npos && 
                    std::find(WrongLetters[W].begin(), WrongLetters[W].end(), CurrentLetter) == WrongLetters[W].end())
                {
                    WrongLetters[W].push_back(CurrentLetter);
                }
            }
        }
        
        
    }
 
    NumGuesses++;
}

void QUORDLE::Turn()
{
    do
    {
        ReceiveInput();
        Compare(Guess);
        GameGoing();
        if (!Finished) {PrintText();}

    } while (!Finished);
    
}
 

bool QUORDLE::IsFinished()
{
    return Finished;
}

void QUORDLE::GameGoing()
{
    if (Complete())
    {
        cout << "Finished in " << NumGuesses << " attempts!" << endl;
        Finished = true;
    }
    else if (Fail()) 
    {
        cout << "Words were: ";
        for (int i = 0; i < WordList.size(); i++)
        {
            if (i == WordList.size())
            {cout << endl;}
            cout << WordList[i] << ", ";
        }
        cout << endl;
        Finished = true;
    }
}



void QUORDLE::ReceiveInput()
{
    cout << endl;
    while (true)
    {
        cout << "(" << NumGuesses + 1  << "/8). " << "Enter Word: ";
        getline(cin, Guess);

        if (Guess.empty() || !AreLetters(Guess))
        {

            continue;
        }
        else if (Guess.size() != 5)
        {

            continue;
        }

        for (char &c : Guess)
        {
            c = tolower(c);
        }
        break; 
    }
    cout << endl;
}

bool QUORDLE::AreLetters(string Input)
{
    if (Input.empty()) return false;
    for (char c : Input)
    {
        if (!isalpha(c))
        {
            return false;
        }
    }
    return true;
}

string QUORDLE::RandomWordGenerator()
{
    vector<string> Words = {};
    ifstream file("Words.txt");
    string Line = "";

    if (file.is_open())
    {
        while (file >> Line)
        {
            if(Line.length() == 5)
            {
                Words.push_back(Line);
            }
        }
        file.close();
    }
    else
    {
        int UserConformation = 0;
        cout << "Error: Text file not found. Press Enter to close app.";
        cin >> UserConformation;
        exit(0);
    }

    random_device Rndm;
    mt19937 gen(Rndm());
    uniform_int_distribution<> distr(0, Words.size() - 1);
    return Words[distr(gen)];
}