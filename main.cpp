#include <iostream>
#include <sstream>
#include "Deck.h"
#include "Player.h"

using namespace std;

int getIntFromUser();

int main() {
    constexpr unsigned int STARTING_HAND_SIZE = 7;
    unsigned long currentPlayerIndex = 0;
    bool reversed = false; // true if reversed
    bool winner = false; // true if somebody won

    Deck deck("standardDeck.csv");
    //TODO: Make playable for more than 2 people
    //TODO: Add the option to use custom deck from an input file?
    //TODO: Add the option to make a custom deck?
    //TODO: Add the option to export deck settings?
    // int numPlayers = getIntFromUser("How many players do you have? Please enter a positive integer: ", 0, )
    Player p1(deck, STARTING_HAND_SIZE, "p1");
    Player p2(deck, STARTING_HAND_SIZE, "p2");

    // TODO: add a way to have more players - either from config file or prompt user
    vector<Player> players = {p1, p2};


    while (!winner) {
        players[currentPlayerIndex].takeTurn();

        if (deck.getCurrent().getNumber() == Card::Reverse && players.size() > 2) {
            reversed = !reversed;
        } else if (deck.getCurrent().getNumber() == Card::Reverse) {
            Player::skipped = true;
        }

        if (players[currentPlayerIndex].getHandSize() == 0) {
            cout << players[currentPlayerIndex].getPlayerName() << " wins!" << endl;
            winner = true;
        }

        if (!reversed && currentPlayerIndex < players.size() - 1) {
            ++currentPlayerIndex;
        } else if (!reversed) {
            currentPlayerIndex = 0;
        } else if (currentPlayerIndex > 0) {
            --currentPlayerIndex;
        } else {
            currentPlayerIndex = players.size() - 1;
        }

    }

    return 0;
}

int getIntFromUser(string message, int low, int high) {
    int num;
    string input;
    while (true) {
        cout << message;
        getline(cin, input);
        stringstream ss(input);
        if (ss >> num && ss.eof() && low <= num && num <= high) {
            return num;
        }
        cout << "Invalid input. ";
    }
}