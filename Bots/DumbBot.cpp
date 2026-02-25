//
// Created by Ben Norton on 2/22/26.
//

#include "DumbBot.h"

DumbBot::DumbBot(Deck& deck, int startingHandSize) : Player(deck, startingHandSize) {
    playableCardIndexes = {};
}

void DumbBot::takeTurn(unsigned long playerNum) {
//iterate through hand, checking if each card is playable and choosing one to play
//(idk what is the worst way to play uno so we should look that up - maybe use best card first?)
//has a chance (25%?) to draw a card instead and reroll this chance
//if it has no playable cards, draws cards until it has one then rolls the chance to draw
    if (cardsToDraw>0) {
        drawCard(cardsToDraw);
        cout << "Player " << playerNum <<  " drew " << cardsToDraw << " cards!" << endl;
        cardsToDraw = 0;
    }

    if (!skipped) {
        playableCardIndexes.clear();
        while (playableCardIndexes.empty()) { // while there are no playable cards,

            for (int i = 0; i < hand.size(); ++i) { // add all playable cards to a playableCards
                if (hand[i].playable(deck.getCurrent())) {
                    playableCardIndexes.push_back(i);
                }
            }
            if (playableCardIndexes.empty()) { // if there are no playable cards, draw a card
                drawCard(1);
            }
        }

        while ((rand() % 10) == 0) { // 10% chance to draw a card and reroll this chance
            cout << "Player " << playerNum <<  " accidentally drew a card" << endl;
            drawCard(1);
        }

        // Try to play a Wild first
        Card playedCard;
        bool cardPlayed = false;
        for (int i : playableCardIndexes) {
            if (hand[i].getColor() == Card::Wild) {
                playedCard = hand[i];
                hand.erase(hand.begin() + i);
                cardPlayed = true;
                break;
            }
        }

        // If no Wild, play the least common color
        if (!cardPlayed) {
            int colorCount[4] = {0,0,0,0};
            for (int i : playableCardIndexes) {
                int c = hand[i].getColor();
                if (c >= 0 && c <= 3) colorCount[c]++;
            }

            // Find color with minimum count
            int minColor = 0;
            for (int c = 1; c < 4; ++c) {
                if (colorCount[c] < colorCount[minColor]) minColor = c;
            }

            // Play first card with that color
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == minColor) {
                    playedCard = hand[i];
                    hand.erase(hand.begin() + i);
                    cardPlayed = true;
                    break;
                }
            }
        }



    } else {
        cout << "Player " << playerNum << " was skipped!" << endl;
        skipped = false;
    }

}

void DumbBot::activateCardEffects(Card& card) {
    if (card.getNumber() == Card::Skip) {
        skipped = true;
    } else if (card.getNumber() == Card::DrawTwo || card.getNumber() == Card::DrawFour) {
        //set CardsToDraw to 2 if draw 2 was played, or 4 if draw 4 was played.
        cardsToDraw = card.getNumber() - 10;
    }
    if (card.getColor() == Card::Wild) {
        card.setColor(rand() % 4);
    }
}