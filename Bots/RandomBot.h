//
// Created by Ben Norton on 2/22/26.
//

#ifndef M2OEP_BNORTON1_SYORK1_RANDOMBOT_H
#define M2OEP_BNORTON1_SYORK1_RANDOMBOT_H

#include "../Player.h"

class RandomBot : public Player {
public:

    /*
     * takeTurn
     * Requires: nothing
     * Modifies: playableCardIndexes, hand
     * Effects: If hand has no playable cards, draws cards until it does.
     * Plays a random card in hand.
     */
    void takeTurn(unsigned long playerNum) override;

    void activateCardEffects(Card& card) override;

    RandomBot(Deck& deck, int startingHandSize);

private:

    vector<int> playableCardIndexes; // vector of the hand indexes of all currently playable cards
};

#endif //M2OEP_BNORTON1_SYORK1_RANDOMBOT_H