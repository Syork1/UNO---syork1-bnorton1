//
// Created by Ben Norton on 2/22/26.
//

#include "Player.h"

bool Player::skipped = false;
int Player::cardsToDraw = 0;

Player::Player(Deck& deck, int startingHandSize) : deck(deck) {
    drawCard(startingHandSize);
}

void Player::drawCard(int amount) {
    for (int i = 0; i<amount; ++i) {
        hand.push_back(deck.drawCard());
    }
}

void Player::takeTurn(unsigned long playerNum) {
    cout << "Player " << playerNum << "'s turn" << endl;
    if (cardsToDraw>0) {
        drawCard(cardsToDraw);
        cout << "You drew " << cardsToDraw << " cards!" << endl;
        cardsToDraw = 0;
    }
    if (!skipped) {
        showHand();

        int index = getPlayableCard();
        Card playedCard = hand[index];
        hand.erase(hand.begin()+index);

        activateCardEffects(playedCard);
        deck.playCard(playedCard);


    } else {
        cout << "You've been skipped!" << endl;
        skipped = false;
    }
}

int Player::getPlayableCard() {
    int number;
    string input;

    while (true) {
        getline(cin, input);  //read entire line

        stringstream ss(input);

        if (ss >> number && ((number < hand.size() && number >= 0 &&
            hand[number].playable(deck.getCurrent())) || (number == -1))) {  //checks if input is valid int
            if (number == -1) {
                drawCard(1);
                showHand();
            } else {
                return number;
            }
        } else if (input.empty()) {
            cout << "No input. Enter a valid index: ";
        } else {
            cout << "Invalid input. Enter the index of a playable color:";
        }
        ss.clear();
    }
}

int Player::getHandSize() {
    return hand.size();
}

void Player::showHand() {
    cout << "\nCurrent" << deck.getCurrent() << endl;
    cout << "\nIndex    Number    Color    " << endl;
    for (int i = 0; i<hand.size(); ++i) {
        cout << i << "   " << hand[i] << endl;
    }
    cout << "Enter the index of a playable card or -1 to draw a card" << endl;
}

int Player::getPlayableColor() {
    int number;
    string input;

    while (true) {
        cout << "Choose the index of the new color" << endl;
        cout << "Red = 0, Yellow = 1, Green = 2, Blue = 3" << endl;
        if (!getline(cin, input)) {
            cin.clear();
            cin.ignore(10000,'\n');
            continue;  // skip if input fails
        }

        stringstream ss(input);
        if (ss >> number && ss.eof() && number >= 0 && number <= 3) {
            return number;
        }

        if (input.empty()) {
            cout << "No input. Enter a color (0-3): " << endl;
        } else {
            cout << "Invalid input. Enter the index of a playable color: " << endl;
        }
        ss.clear();
    }
}

void Player::activateCardEffects(Card& card) {
    if (card.getNumber() == Card::Skip) {
        skipped = true;
    } else if (card.getNumber() == Card::DrawTwo || card.getNumber() == Card::DrawFour) {
        //set CardsToDraw to 2 if draw 2 was played, or 4 if draw 4 was played.
        cardsToDraw = card.getNumber() - 10;
    }
    if (card.getColor() == Card::Wild) {
        card.setColor(getPlayableColor());
    }
}