//
// Created by Ben Norton on 2/22/26.
//

#include "RandomBot.h"

RandomBot::RandomBot(Deck& deck, int startingHandSize) : Player(deck, startingHandSize) {}

void RandomBot::takeTurn(unsigned long playerNum) {
    //iterate through hand, checking if each card is playable and choosing a random playable card
    //if it has no playable cards, draws cards until it does then plays that one

    if (cardsToDraw>0) {
        drawCard(cardsToDraw);
        cout << "Player " << playerNum <<  " drew " << cardsToDraw << " cards!" << endl;
        cardsToDraw = 0;
    }

    if (!skipped) {
        while (playableCardIndexes.empty()) { // while there are no playable cards,

            for (int i = 0; i < hand.size(); ++i) { // add all playable cards to a playableCards
                if (hand[i].playable(deck.getCurrent())) {
                    playableCardIndexes.push_back(i);
                }
            }
            if (!playableCardIndexes.empty()) { // if there are no playable cards, draw a card
                drawCard(1);
            }
        }

        int index = rand() % playableCardIndexes.size();
        Card playedCard = hand[playableCardIndexes[index]];
        hand.erase(hand.begin() + playableCardIndexes[index]);

        cout << "Player " << playerNum << " played a " << playedCard.getColor() << " " <<
            playedCard.getNumber() << "!" << endl;
        deck.playCard(playedCard);



    } else {
        cout << "Player " << playerNum << " was skipped!" << endl;
        skipped = false;
    }
}

void RandomBot::activateCardEffects(Card card) {
    if (card.getNumber() == Card::Skip || card.getNumber() == Card::Reverse) {
        //TODO: actually implement reverses (in 2 player they do the same thing as skips)
        skipped = true;
    } else if (card.getNumber() == Card::DrawTwo || card.getNumber() == Card::DrawFour) {
        //set CardsToDraw to 2 if draw 2 was played, or 4 if draw 4 was played.
        cardsToDraw = card.getNumber() - 10;  //TODO: make this less stupid if you want
    }
    if (card.getColor() == Card::Wild) {
        card.setColor(rand() % 4);
    }
}