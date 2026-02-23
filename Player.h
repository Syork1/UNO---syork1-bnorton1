//
// Created by Ben Norton on 2/22/26.
//

#ifndef M2OEP_BNORTON1_SYORK1_PLAYER_H
#define M2OEP_BNORTON1_SYORK1_PLAYER_H

#include "Deck.h"
#include "Card.h"
#include <vector>
#include <sstream>

using namespace std;

class Player {
public:
    static bool skipped; //if true, next person's turn will be skipped
    static int cardsToDraw; //at the beginning of the next turn, the active player draws this many cards
    static string playerName; //Player's name

    vector<Card> hand;
    Deck& deck;

    /*
     * Constructor
     * Requires: Deck& deck, int StartingHandSize
     * Modifies:
     * Effects: draws a number of cards equal to StartingHandSize and selects deck to draw from
     */
    Player(Deck& deck, int StartingHandSize, string name);

    /*
     * drawCard
     * Requires: int amount
     * Modifies:
     * Effects: adds an amount of new cards to your hand
     */
    void drawCard(int amount);

    /*
     * takeTurn
     * Requires:
     * Modifies:
     * Effects: Prints hand, allows you to draw new cards
     * and allows you to play one card (if not skipped).
     */
    void takeTurn();

    /*
     * getHandSize
     * Requires:
     * Modifies:
     * Effects: returns hand size
     */
    int getHandSize();

    /*
     * getPlayerName
     * Requires:
     * Modifies:
     * Effects: returns player's name
     */
    string getPlayerName();

protected:

    /*
         * showHand()
         * Requires:
         * Modifies:
         * Effects: Prints every card in had to console
         */
    void showHand();

    /*
     * getPlayableCard
     * Requires:
     * Modifies:
     * Effects: Prompts user to either draw a card or play a card,
     * loops until they select a playable card
     */
    int getPlayableCard();

    /*
     * getPlayableColor
     * Requires:
     * Modifies:
     * Effects: Prompts user for a color. Used by wild cards.
     */
    int getPlayableColor();

    /*
     * activateCardEffects
     * Requires: played card
     * Modifies:
     * Effects: Activates a played card's effect (i.e. draw 2, skip, etc).
     */
    void activateCardEffects(Card card);
};


#endif //M2OEP_BNORTON1_SYORK1_PLAYER_H