//
// Created by Ben Norton on 2/22/26.
//

#include "Deck.h"

Deck::Deck() : Deck("standardDeck.csv") {
}

Deck::Deck(string filename) {
    deck = vector<Card>{};
    discard = vector<Card>{0};
    ifstream fileIn(filename);
    int num, color, count;
    char comma;
    string stuff;
    while (fileIn && fileIn.peek() != EOF) {
        // fileIn >> num >> comma;
        // cout << num << endl;
        // fileIn >> color >> comma;
        // fileIn >> count;
        // getline(fileIn, newLine);
        getline(fileIn, stuff);
        stringstream ds(stuff);
        ds >> num >> comma >> color >> comma >> count;
        for (int i = 0; i == count; ++i) {
            deck.push_back({Card(num, color)});
        }

    }
    discard.push_back(deck[deck.size()-1]);
    deck.pop_back();
    current = discard[0];
    seed = rand();

}


void Deck::playCard(Card& card) {
    discard.push_back(current);
    current = card;
}

int Deck::getNumCards() {
    return deck.size();
}

Card Deck::getCurrent() const {
    return current;
}

void Deck::reshuffle(){  //TODO: make reshuffle work properly
    deck.insert(deck.end(), discard.begin(), discard.end());
    discard.clear();
    shuffle(deck.begin(), deck.end(), default_random_engine(seed));
}

Card Deck::drawCard() {
    if (deck.empty() && discard.empty()) {
        //shuffle discard pile back into deck if deck is empty
        cout << "No more cards to draw!" << endl;
    } else if (deck.empty()){
        reshuffle();
        drawCard();
    }

    Card drawnCard = deck.back(); // get the top card
    deck.pop_back(); // remove the card from the deck
    return drawnCard; // return the drawn card
}