#include <iostream>
#include <string>
#include <cstdlib> 
#include <ctime>   
#include <cctype>  

using namespace std;

//GAME VARIABLES (Global State)
int player_energy = 10;
bool case_solved = false;
string current_location = "office"; //This is location where player starts

// Clue 
bool found_torn_letter = false;
bool found_empty_safe = false;
bool found_cash_bag = false; //This is the main clue to win

//The truth of the case
const string CULPRIT = "cook";
const string KEY_CLUE = "Bag of Cash";


// Function prototypes
void show_intro();
void show_location();
void handle_move();
void handle_search();
void handle_talk();
void handle_accuse();
string get_input(); //to get user input
void handle_input(string player_choice);


int main() {
    srand(time(0));

    show_intro(); //Show the story one time

    while (player_energy > 0 && !case_solved) {

        //Show the player where they are
        show_location();

        //Show their status
        cout << "Energy: " << player_energy << endl;

        //Get the player's command
        cout << "What do you do? > ";
        string choice = get_input();


        //Handle the command
        handle_input(choice);

        cout << "----------------------------------------" << endl;
    }

    //GAME OVER
    //This code runs AFTER the finished.

    if (case_solved) {
        cout << "Case Solved! Well done, detective!" << endl;
    }
    else {
        cout << "Energy depleted or case lost. The killer escaped. GAME OVER." << endl;
    }

    return 0;
}



//Gets a line of input from the user.

string get_input() {
    string input;
    getline(cin, input); // This reads the whole line, spaces included
    return input;
}


//prints the starting story one time

void show_intro() {
    cout << "========================================" << endl;
    cout << "          THE DETECTIVE GAME " << endl;
    cout << "========================================" << endl;
    cout << "The boss, Mr. Naredar, has been killed in his Office." << endl;
    cout << "The (money box) is open and empty." << endl;
    cout << "You are the detective. You must find the killer." << endl;
    cout << "You have " << player_energy << " energy. Every action costs 1 energy." << endl;
    cout << "Type 'move', 'search', 'talk', or 'accuse' to play." << endl;
    cout << "----------------------------------------" << endl;
}


// Checks the 'current_location' and prints the description

void show_location() {
    cout << "--- You are in the " << current_location << " ---" << endl;

    if (current_location == "office") {
        cout << "This is where Mr. Narendar was killed." << endl;
        cout << "You see a 'table' and an open (money box)." << endl;
        cout << " What you want to do? " << endl;
        cout << "move ? , search ?, talk ?, or accuse (final decision) ?" << endl;
        cout << "and u can only move in hall from here" << endl;

    }
    else if (current_location == "hall") {
        cout << "You are in the main hall." << endl;
        cout << "You can 'move' to the office, kitchen, or living room from here ." << endl;

    }
    else if (current_location == "kitchen") {
        cout << "You are in the Kitchen. The Cook is here." << endl;
        cout << "He looks very nervous and is sweating." << endl;
        cout << "You can  only 'move' to the hall from here." << endl;

    }
    else if (current_location == "living room") {
        cout << "You are in the Living Room. The wife is here." << endl;
        cout << "She looks very sad." << endl;
        cout << "You can only 'move' to the hall." << endl;
    }
}


// Asks player where to move and updates location.
void handle_move() {
    player_energy--; //moving costs 1 energy
    string choice;
    if (current_location == "office") {
        cout << "Go to 'hall'? ";
        choice = get_input();
        if (choice == "hall") {
            current_location = "hall";
        }
        else {
            cout << "You can't go there." << endl;
        }

    }
    else if (current_location == "hall") {
        cout << "Go to 'office', 'kitchen', or 'living room'? ";
        choice = get_input();
        if (choice == "office") {
            current_location = "office";
        }
        else if (choice == "kitchen") {
            current_location = "kitchen";
        }
        else if (choice == "living room") {
            current_location = "living room";
        }
        else {
            cout << "You can't go there." << endl;
        }

    }
    else if (current_location == "kitchen" || current_location == "living room") {
        //Kitchen and Living Room only connect back to the Hall
        cout << "Go to 'hall'? ";
        choice = get_input();
        if (choice == "hall") {
            current_location = "hall";
        }
        else {
            cout << "You can't go there." << endl;
        }
    }
}

//player search the current room for clues

void handle_search() {
    player_energy--; //Searching costs 1 energy

    if (current_location == "office") {
        cout << "You search the Office..." << endl;
        if (!found_torn_letter) {
            cout << "You search the table and find a 'Torn Letter' " << endl;
            cout << "It says: '...you owe me my money...'" << endl;
            found_torn_letter = true;
        }
        else if (!found_empty_safe) {
            cout << "You look in the safe. It is completely empty!" << endl;
            found_empty_safe = true;
        }
        else {
            cout << "You search again, but find no new clues." << endl; // if he again search
        }

    }
    else if (current_location == "kitchen") {
        cout << "You search the Kitchen..." << endl;
        if (found_cash_bag) {
            cout << "You already found the cash. Nothing else is hidden here." << endl;
        }
        else {
            //This is the random 50/50 chance to find the main clue 

            if ((rand() % 2) + 1 == 1) {
                cout << ">>> You find a 'Bag of Cash' hidden under the floor! <<<" << endl;
                cout << "This is the stolen money, This is the main clue " << endl;
                found_cash_bag = true;
            }
            else {
                cout << "You search all the cupboards but find nothing..." << endl;
            }
        }

    }
    else {
        cout << "You search, but find nothing interesting in this room." << endl;
    }
}


//player talk to people in the room.

void handle_talk() {
    player_energy--; //talking costs 1 energy

    if (current_location == "kitchen") {
        cout << "You talk to the Cook." << endl;
        if (found_torn_letter) {
            cout << "You show him the 'Torn Letter'." << endl;
            cout << "He yells: 'I don't know what that is! Get out!'" << endl;
        }
        else {
            cout << "Cook: 'I was cooking all day! I saw nothing!'" << endl;
        }

    }
    else if (current_location == "living room") {
        cout << "You talk to the Wife." << endl;
        cout << "Wife: 'I heard my husband arguing with the Cook today.'" << endl;
        cout << "Wife: 'The Cook was very loud and angry about money!'" << endl;

    }
    else {
        cout << "There is no one here to talk to." << endl;
    }
}


//player accuse a suspect and win or lose.

void handle_accuse() {
    player_energy--; //Accusing costs 1 energy
    cout << "--- FINAL ACCUSATION ---" << endl;

    cout << "Who is the killer? 'cook' or 'wife'? ";
    string who = get_input();

    if (who == CULPRIT) {
        // Player accused the right person. Now check for proof.
        if (found_cash_bag == true) {
            cout << "You accused the " << CULPRIT << ". You are correct!" << endl;
            cout << "You found the stolen 'Bag of Cash' as proof!" << endl;
            cout << "Congratulations, you solved the case!" << endl;
            case_solved = true; //This will stop the game loop
        }
        else {
            cout << "You accused the " << CULPRIT << ", but you have NO PROOF." << endl;
            cout << "You needed to find the stolen cash first!" << endl;
            cout << "You lose the case. GAME OVER." << endl;
            player_energy = 0; //End the game
        }

    }
    else {
        // Player accused the wrong person.
        cout << "You accused " << who << ". They are innocent!" << endl;
        cout << "The real killer got away. GAME OVER." << endl;
        player_energy = 0; //End the game
    }
}


//This function is the "brain" that calls other functions
void handle_input(string player_choice) {
    if (player_choice == "move") {
        handle_move();
    }
    else if (player_choice == "search") {
        handle_search();
    }
    else if (player_choice == "talk") {
        handle_talk();
    }
    else if (player_choice == "accuse") {
        handle_accuse();
    }

    else {
        cout << "Invalid command. Please type 'move', 'search', 'talk', or 'accuse'." << endl;
    }
}




