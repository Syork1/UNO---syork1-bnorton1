//
// Created by Ben Norton on 2/22/26.
//

#ifndef M2OEP_BNORTON1_SYORK1_CARD_H
#define M2OEP_BNORTON1_SYORK1_CARD_H

#include <iomanip>

using std::right, std::setw, std::ostream;

class Card {

private:
    int number;
    int color;
public:
    enum color
    {
        Red = 0,
        Yellow = 1,
        Green = 2,
        Blue = 3,
        Wild = 4,
        // Purple = 5,
        // Orange = 6,
        // Gold = 7,
        // Silver = 8,
        // Pink = 9,
        // Lime = 10,
        // Indigo = 11
    };
    enum number
    {
        Zero,
        One,
        Two,
        Three,
        Four,
        Five,
        Six,
        Seven,
        Eight,
        Nine,
        Skip = 10,
        Reverse = 11,
        DrawTwo = 12,
        WildCard = 13,
        DrawFour = 14
        //TODO: add more card types
    };
    /*
     * Default constructor
     * Requires: nothing
     * Modifies: number, color
     * Effects: Makes wild card
     */
    Card();
    /*
     * Constructor
     * Requires: number, color
     * Modifies: number, color
     * Effects: Sets number and color
     */
    Card(int number, int color);

    /*
     * getNumber
     * Requires: nothing
     * Modifies: nothing
     * Effects: gets number
     */
    int getNumber() const;

    /*
     * getColor
     * Requires: nothing
     * Modifies: nothing
     * Effects: gets color
     */
    int getColor() const;

    /*
     * setNumber
     * Requires: nothing
     * Modifies: nothing
     * Effects: sets number
     */
    void setNumber(int number);

    /*
     * setColor
     * Requires: nothing
     * Modifies: nothing
     * Effects: sets color
     */
    void setColor(int color);

    /*
     * playable
     * Requires: const Card& c
     * Modifies: nothing
     * Effects: Checks if the card can be played on card c
     */
    bool playable (const Card& c);

    /*
     * <<
     * Requires: outs, card
     * Modifies: nothing
     * Effects: Prints a cards number and color
     */
    friend ostream& operator << (ostream& outs, const Card& c);


};

#endif //M2OEP_BNORTON1_SYORK1_CARD_H