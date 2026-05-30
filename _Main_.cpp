
#include "GAMEMECH.h"


string ReceiveInput();
bool Playing(string Input);

int main()
{

    do
    {
        QUORDLE Game;
        Game.Turn();
    } while (Playing(ReceiveInput()));

    
    cin.clear(); 
    cin.ignore(numeric_limits<streamsize>::max(), '\n');        



    return 0;
}

bool Playing(string Input)
{
    if (Input == "y")
    {
        return true;
    }
    else
    {
        return false;
    }
}

string ReceiveInput()
{
    string Input = "";
    while (true)
    {
        cout << "\nPlay Again? (y/n): ";
        if (!(cin >> Input)) continue;
        
        if (Input.empty())
        {

            continue;
        }
    
        for (char &c : Input)
        {
            c = tolower(c);
        }
        
        if (Input == "y" || Input == "n")
        { return Input; }
        
    }
}



