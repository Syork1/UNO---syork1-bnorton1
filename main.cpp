#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "Deck.h"
#include "Player.h"
#include "Bots/SmartBot.h"
#include "Bots/DumbBot.h"
#include "Bots/RandomBot.h"
#include "Bots/CheatBot.h"

using namespace std;

int getIntFromUser(const string& message, const int& low, const int& high);

int main() {
    cout << "Welcome to Uno!" << endl;
    constexpr unsigned int STARTING_HAND_SIZE = 7;
    constexpr unsigned int MIN_TOTAL_PLAYERS = 2;
    unsigned long currentPlayerIndex = 0;
    bool reversed = false; // true if reversed
    bool winner = false; // true if somebody won
    // Select and initialize deck
    string deckName = "standardDeck.csv";
    int deckPref = getIntFromUser("Please enter [0] to use the standard deck or [1] to view deck options: ", 0, 1);
    if (deckPref == 1) {
        // List custom deck names
        ifstream deckIn("../Decks/decks.txt");
        string name;
        vector<string> deckNames;
        while (getline(deckIn, name)) {
            deckNames.push_back(name);
        }
        for (int i = 0; i < deckNames.size(); ++i) {
            cout << right << setw(4) << i + 1 << ". " << deckNames[i] << endl;
        }
        int deckSelect = getIntFromUser("Please enter the index of the deck you would like to use: ", 0, deckNames.size());
        deckName = deckNames[deckSelect - 1];
    }
    Deck deck(deckName);
    // Add players
    int numPlayers = getIntFromUser("How many players are there? Please enter an integer: ", 0, deck.getNumCards()/7 - 1);
    vector<Player*> players = {};
    for (int i = 0; i < numPlayers; ++i) {
        players.push_back(new Player(deck, STARTING_HAND_SIZE));
    }
    // Add bots
    int botsNeeded = 0; // Total players + bots must be 2 or more
    if (numPlayers <2) botsNeeded = MIN_TOTAL_PLAYERS - numPlayers;
    int numBots = getIntFromUser("How many bots would you like? Please enter an integer: ", botsNeeded, deck.getNumCards()/7 - 1 - numPlayers);
    for (int i = 0; i < numBots; ++i) {
        int botType = getIntFromUser("What kind of bot do you want? Smart [0], Dumb [1], Random [2], or Cheat [3]: ", 0, 3);
        if (botType == 0) players.push_back(new SmartBot(deck, STARTING_HAND_SIZE));
        else if (botType == 1) players.push_back(new DumbBot(deck, STARTING_HAND_SIZE));
        else if (botType == 2) players.push_back(new RandomBot(deck, STARTING_HAND_SIZE));
        else players.push_back(new CheatBot(deck, STARTING_HAND_SIZE));
    }

    // Main game loop
    while (!winner) {
        players[currentPlayerIndex]->takeTurn(currentPlayerIndex + 1);

        if (deck.getNumCards() == 0) deck.reshuffle();

        if (deck.getCurrent().getNumber() == Card::Reverse && players.size() > 2) {
            reversed = !reversed;
        }/* else if (deck.getCurrent().getNumber() == Card::Reverse) {
            Player::skipped = true;
        }*/

        if (players[currentPlayerIndex]->getHandSize() == 0) {
            cout << "Player" << currentPlayerIndex + 1 << " wins!" << endl;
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

int getIntFromUser(const string& message, const int& low, const int& high) {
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