#include<iostream>
#include<vector>
#include<random>
using namespace std;


#ifndef GAMEMECH_H
#define GAMEMECH_H





class QUORDLE
{
   public: 
    QUORDLE();
    bool AreLetters(string Input);
    void  PrintText(), Turn(), GameGoing();
    bool Complete(), Fail(), IsFinished();

   private:
   
    
    int WordsGuessed = 0, NumGuesses = 0;
    string Guess = "";
    bool Finished = false;
    vector<string> WordList = {}, CorrectSpots = {};
    vector<vector<char>> WrongSpots = {}, WrongLetters = {};
    vector<bool> WordSolved = {};
    void  Compare(string Input), ReceiveInput();
    string RandomWordGenerator();

};

#endif