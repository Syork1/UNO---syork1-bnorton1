//
// Created by Ben Norton on 2/22/26.
//

#ifndef M2OEP_BNORTON1_SYORK1_DECK_H
#define M2OEP_BNORTON1_SYORK1_DECK_H


#include <vector>
#include <string>
#include <random>
#include <iostream>
#include <fstream>
#include <chrono>
#include <sstream>
#include <algorithm>

#include "Card.h"

using std::vector, std::string, std::ifstream, std::default_random_engine, std::random_device,
      std::stringstream, std::cout, std::endl, std::chrono::system_clock;


class Deck {
private:
    vector<Card> deck;
    vector<Card> discard;
    Card current;

    // Helper methods
    string randomBinaryString(); // for shuffle
    vector<Card> cardShuffle(vector<Card> inputVec); // also for shuffle lol

public:


    /*
     * Constructor
     * Requires:
     * Modifies: deck
     * Effects: makes deck with default uno cards
     */
    Deck();
    //TODO: add details to README when you're done with file i/o
    /*
         * Constructor
         * Requires: zeros, nonzeros, skips, reverses, draw2s, wilds, draw4s
         * Modifies: deck
         * Effects: makes deck with a chosen amount of each card
         */
    Deck(string filename);

    /*
     * playCard
     * Requires: Card& card
     * Modifies:
     * Effects: Sets current card to newly played card and puts old one in the discard pile
     */
    void playCard(Card& card);

    int getNumCards();
    int getNumDiscards();

    /*
    * getCurrent
    * Requires:
    * Modifies:
    * Effects: returns current card
    */

    Card getCurrent() const;
    /*
    * reshuffle
    * Requires:
    * Modifies:
    * Effects: Shuffles discard pile into deck
    */
    void reshuffle();

    /*
    * drawCard
    * Requires:
    * Modifies:
    * Effects: draws a card
    */
    Card drawCard();


};


#endif //M2OEP_BNORTON1_SYORK1_DECK_H