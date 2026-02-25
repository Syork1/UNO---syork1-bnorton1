//
// Created by Ben Norton on 2/22/26.
//

#include "CheatBot.h"

CheatBot::CheatBot(Deck& deck, int startingHandSize) : Player(deck, startingHandSize) {}

void CheatBot::takeTurn(unsigned long playerNum) {
    if (cardsToDraw>0) {
        drawCard(cardsToDraw);
        cout << "Player " << playerNum <<  " drew " << cardsToDraw << " cards!" << endl;
        cardsToDraw = 0;
    }

    if (!skipped) {
        Card playedCard;
        bool cardPlayed = false;

        while (playableCardIndexes.empty() && !cardPlayed) { // while there are no playable cards,

            for (int i = 0; i < hand.size(); ++i) { // add all playable cards to a playableCards
                if (hand[i].playable(deck.getCurrent())) {
                    playableCardIndexes.push_back(i);
                }
            }
            if (!playableCardIndexes.empty()) { // if there are no playable cards, 10% chance
                if ((rand() % 10) == 9) {       // to cheat and play a random card, then draws a card
                    playedCard = hand[0];       // if a card wasn't cheated in
                    cardPlayed = true;
                }
                else {
                    drawCard(1);
                }

            }
        }

        int reds = 0;
        int yellows = 0;
        int greens = 0;
        int blues = 0;

        for (int i : playableCardIndexes) {
            switch (hand[i].getColor()) {
                case 0: {
                    reds++;
                    break;
                }
                case 1: {
                    yellows++;
                    break;
                }
                case 2: {
                    greens++;
                    break;
                }
                case 3: {
                    blues++;
                    break;
                }
            }
        }


        if (reds >= yellows && reds >= greens && reds >= blues) {
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Red && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
            }
        }

        else if (yellows >= reds && yellows >= greens && yellows >= blues) {
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Yellow && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
            }
        }

        else if (greens >= reds && greens >= yellows && greens >= blues) {
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Green && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
            }
        }

        else if (blues >= reds && blues >= yellows && blues >= greens) {
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Blue && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
            }
        }

        // if hand has only wilds, play one
        for (int i : playableCardIndexes) {
            if (hand[i].getColor() == Card::Wild) {
                playedCard = hand[playableCardIndexes[i]];
                hand.erase(hand.begin() + playableCardIndexes[i]);
                cardPlayed = true;
                break;
            }
        }
        cout << "Player " << playerNum << " played a " << playedCard.getColor() << " " <<
            playedCard.getNumber() << "!" << endl;
        deck.playCard(playedCard);



    } else {
        cout << "Player " << playerNum << " was skipped!" << endl;
        skipped = false;
    }
}

void CheatBot::activateCardEffects(Card card) {
    if (card.getNumber() == Card::Skip || card.getNumber() == Card::Reverse) {
        //TODO: actually implement reverses (in 2 player they do the same thing as skips)
        skipped = true;
    } else if (card.getNumber() == Card::DrawTwo || card.getNumber() == Card::DrawFour) {
        //set CardsToDraw to 2 if draw 2 was played, or 4 if draw 4 was played.
        cardsToDraw = card.getNumber() - 10;
    }
    if (card.getColor() == Card::Wild) {
        card.setColor(rand() % 4);
    }
}