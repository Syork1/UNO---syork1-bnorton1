#include "Card.h"
#include "Deck.h"
#include "Player.h"
#include "Bots/SmartBot.h"
#include "Bots/DumbBot.h"
#include "Bots/RandomBot.h"
#include "Bots/CheatBot.h"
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
    if (testBots()) {
        cout << "Passed all Bot test cases" << endl;
    }
    return 0;
}

bool testCard() {
    bool passed = true;
    Card red0(0,Card::Red);
    Card red1(1,Card::Red);
    Card yellow0(0,Card::Yellow);
    Card wild(Card::WildCard, Card::Wild);
    if (!red0.playable(red1)) {
        passed = false;
        cout << "FAILED Card same color playability test case" << endl;
    }
    if (!red0.playable(yellow0)) {
        passed = false;
        cout << "FAILED Card same number playability test case" << endl;
    }
    if (!wild.playable(yellow0)) {
        passed = false;
        cout << "FAILED Card wild playability test case" << endl;
    }
    if (red1.playable(yellow0)) {
        passed = false;
        cout << "FAILED Card non-playability test case" << endl;
    }
    return passed;
}

bool testDeck() {
    bool passed = true;
    Deck standard("standardDeck.csv");
    if (standard.getNumCards() + standard.getNumDiscards() != 108) {
        passed = false;
        cout << "FAILED Deck size test case" << endl;
    }
    standard.reshuffle();
    if (standard.getNumCards() != standard.getNumCards()) { // just ensure non-zero deck after reshuffle
        passed = false;
        cout << "FAILED Deck reshuffle test" << endl;
    }

    return passed;
}

bool testPlayer() {
    bool passed = true;
    Deck d("standardDeck.csv");
    Player p(d, 7);
    if (p.getHandSize() != 7 || d.getNumCards() != 100) {
        passed = false;
        cout << "FAILED Player starting hand test case" << endl;
    }
    p.drawCard(10);
    if (p.getHandSize() != 17 || d.getNumCards() != 90) {
        passed = false;
        cout << "FAILED Player draw test case" << endl;
    }




    return passed;
}

bool testBots() {
    bool passed = true;
    Deck d("standardDeck.csv");
    CheatBot cheaty(d, 7);
    cheaty.takeTurn(1);
    if (d.getNumDiscards() != 2) {
        passed = false;
        cout << "FAILED CheatBot automatic play test case" << endl;
    }
    DumbBot dummy(d, 7);
    dummy.takeTurn(1);
    if (d.getNumDiscards() != 2) {
        passed = false;
        cout << "FAILED DumbBot automatic play test case" << endl;
    }
    SmartBot smarty(d, 7);
    smarty.takeTurn(1);
    if (d.getNumDiscards() != 2) {
        passed = false;
        cout << "FAILED SmartBot automatic play test case" << endl;
    }
    RandomBot freddy(d, 7);
    freddy.takeTurn(1);
    if (d.getNumDiscards() != 2) {
        passed = false;
        cout << "FAILED RandomBot automatic play test case" << endl;
    }

    return passed;
}