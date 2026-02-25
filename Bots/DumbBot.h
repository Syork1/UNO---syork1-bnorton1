//
// Created by Ben Norton on 2/22/26.
//

#ifndef M2OEP_BNORTON1_SYORK1_DUMBBOT_H
#define M2OEP_BNORTON1_SYORK1_DUMBBOT_H


#include "../Player.h"


class DumbBot : public Player{
public:

    DumbBot(Deck& deck, int startingHandSize);

    /*
     * takeTurn
     * Requires: nothing
     * Modifies: playableCardIndexes, hand
     * Effects: 10% chance to draw a card and repeat this chance at the start of its turn.
     * Plays wild cards first, then the color you have the least of.
     */
    void takeTurn(unsigned long playerNum) override;



private:

    vector<int> playableCardIndexes; // vector of the hand indexes of all currently playable cards

    /*
     * activateCardEffects
     * Requires: Card card
     * Modifies: nothing
     * Effects: activates the effects of a played skip, reverse, draw 2, or draw 4.
     */
    void activateCardEffects(Card& card) override;
};


#endif //M2OEP_BNORTON1_SYORK1_DUMBBOT_H