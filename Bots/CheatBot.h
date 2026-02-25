//
// Created by Ben Norton on 2/22/26.
//

#ifndef M2OEP_BNORTON1_SYORK1_CHEATBOT_H
#define M2OEP_BNORTON1_SYORK1_CHEATBOT_H

#include "../Player.h"

class CheatBot : public Player {
public:

    /*
     * takeTurn
     * Requires: nothing
     * Modifies: playableCardIndexes, hand
     * Effects: If hand has no playable cards, 10% chance to cheat and play the oldest card in
     * its hand, and a 90% chance to draw a card and repeat as usual. Plays a card of the non-wild
     * color you have the most of, or a wild card if it's all you have left.
     */
    void takeTurn(unsigned long playerNum) override;

    CheatBot(Deck& deck, int startingHandSize);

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


#endif //M2OEP_BNORTON1_SYORK1_CHEATBOT_H