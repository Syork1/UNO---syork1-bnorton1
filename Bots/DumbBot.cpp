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
        while (playableCardIndexes.empty()) { // while there are no playable cards,

            for (int i = 0; i < hand.size(); ++i) { // add all playable cards to a playableCards
                if (hand[i].playable(deck.getCurrent())) {
                    playableCardIndexes.push_back(i);
                }
            }
            if (!playableCardIndexes.empty()) { // if there are no playable cards, draw a card
                if(rand() % 10 == 0){
                deck.playCard(hand[0]);
                }
                drawCard(1);
            }
        }

        while ((rand() % 10) == 0) { // 10% chance to draw a card and reroll this chance
            cout << "Player " << playerNum <<  " accidentally drew a card" << endl;
            drawCard(1);
        }

        Card playedCard;
        bool cardPlayed = false;

        for (int i : playableCardIndexes) { // if hand has a wild card, play it.
            if (hand[i].getColor() == Card::Wild) {
                playedCard = hand[playableCardIndexes[i]];
                hand.erase(hand.begin() + playableCardIndexes[i]);
                cardPlayed = true;
                break;
            }
        }

        int reds = 0;
        int yellows = 0;
        int greens = 0;
        int blues = 0;

        if (!cardPlayed) {
            for (int i : playableCardIndexes) {
                switch (hand[i].getColor()) {
                    case Card::Red: {
                        reds++;
                        break;
                    }
                    case Card::Yellow: {
                        yellows++;
                        break;
                    }
                    case Card::Green: {
                        greens++;
                        break;
                    }
                    case Card::Blue: {
                        blues++;
                        break;
                    }
                }
            }
        }


        if (reds <= yellows && reds <= greens && reds <= blues) {
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Red && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
            }
        }

        else if (yellows <= reds && yellows <= greens && yellows <= blues) {
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Yellow && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
            }
        }

        else if (greens <= reds && greens <= yellows && greens <= blues) {
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Green && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
            }
        }

        else{
            for (int i : playableCardIndexes) {
                if (hand[i].getColor() == Card::Blue && !cardPlayed) {
                    playedCard = hand[playableCardIndexes[i]];
                    hand.erase(hand.begin() + playableCardIndexes[i]);
                    cardPlayed = true;
                }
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

void DumbBot::activateCardEffects(Card card) {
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