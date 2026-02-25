#include "Card.h"
#include "Deck.h"
#include "Player.h"
#include <iostream>
using namespace std;

bool testCard();
bool testDeck();
bool testPlayer();
bool testBots();

int main() {
    if (testCard()) {
        cout << "Passed all Card test cases" << endl;
    }
    if (testDeck()) {
        cout << "Passed all Deck test cases" << endl;
    }
    if (testPlayer()) {
        cout << "Passed all Player test cases" << endl;
    }
    return 0;
}

bool testCard() {
    bool passed = true;
    // Sky Monster is abstract so we can only access it through the child classes
    Card c(0,0);
    Card c2(1,0);
    Card c3(0,1);
    if (!c.playable(c2) || !c.playable(c3)) {
        passed = false;
        cout << "FAILED Card playability test case" << endl;
    }
    return passed;
}

bool testDeck() {
    bool passed = true;

    return passed;
}

bool testPlayer() {
    bool passed = true;

    return passed;
}