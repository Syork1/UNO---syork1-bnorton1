//
// Created by Ben Norton on 2/22/26.
//

#include "CheatBot.h"

CheatBot::CheatBot(Deck& deck, int startingHandSize) : Player(deck, startingHandSize) {}

void CheatBot::takeTurn(unsigned long playerNum) {
    //iterate through hand, checking if each card is playable and choosing the best one to play
    //(look up the best way to play uno strategically)
    //if it has no playable cards, draws cards until it has one
    if (cardsToDraw>0) {
        drawCard(cardsToDraw);
        cout << "Player " << playerNum <<  " drew " << cardsToDraw << " cards!" << endl;
        cardsToDraw = 0;
    }

    if (!skipped) {
        playableCardIndexes.clear();
        // Build list of playable cards; draw if none, or cheat randomly
        while (playableCardIndexes.empty()) {
            for (int i = 0; i < hand.size(); ++i) {
                if (hand[i].playable(deck.getCurrent())) {
                    playableCardIndexes.push_back(i);
                }
            }

            if (playableCardIndexes.empty()) {
                if (rand() % 10 == 9) {
                    // Cheat: pick a random card from hand anyway
                    int cheatIndex = rand() % hand.size();
                    playableCardIndexes.push_back(cheatIndex);
                    cout << "CheatBot " << playerNum << " is cheating!" << endl;
                } else {
                    drawCard(1);
                }
            }
        }
        Card playedCard;
        bool cardPlayed = false;



        int colorCount[4] = {0,0,0,0};
        for (int i : playableCardIndexes) {
            int c = hand[i].getColor();
            if (c >= 0 && c <= 3) colorCount[c]++;
        }


        int chosenIndex = playableCardIndexes[0];
        int maxCount = -1;
        for (int i : playableCardIndexes) {
            int c = hand[i].getColor();
            if (c >= 0 && c <= 3 && colorCount[c] > maxCount) {
                chosenIndex = i;
                maxCount = colorCount[c];
            }
        }

        playedCard = hand[chosenIndex];
        hand.erase(hand.begin() + chosenIndex);
        activateCardEffects(playedCard);

        cout << "Player " << playerNum << " played:\n" << playedCard << endl;
        deck.playCard(playedCard);


    } else {
        cout << "Player " << playerNum << " was skipped!" << endl;
        skipped = false;
    }
}

void CheatBot::activateCardEffects(Card& card) {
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