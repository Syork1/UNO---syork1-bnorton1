//
// Created by Ben Norton on 2/22/26.
//

#include "Card.h"

Card::Card() {
        this->number = WildCard;
        this->color = Wild;
}

//constructor
Card::Card(int number, int color) {
        this->number = number;
        this->color = color;
}

//getters
int Card::getNumber() const {
        return number;
}
int Card::getColor() const {
        return color;
}

//setters
void Card::setNumber(int number) {
        this->number = number;
}
void Card::setColor(int color) {
        this->color = color;
}

bool Card::playable (const Card& c) {
        return (c.number == number || c.color == color || (color == Wild));
}


//overloaded operator

ostream& operator << (ostream& outs, const Card& c) {
        switch (c.number) {
                case Card::Skip:
                        outs << right << setw(8)<< "Skip";
                        break;
                case Card::Reverse:
                        outs << right << setw(8)<< "Reverse";
                        break;
                case Card::DrawTwo:
                        outs << right << setw(8)<< "+2";
                        break;
                case Card::WildCard:
                        outs << right << setw(8)<< "Wild";
                        break;
                case Card::DrawFour:
                        outs << right << setw(8)<< "+4";
                        break;
                default:
                        outs << right << setw(8)<< c.number;
                        break;
        }
        switch (c.color) {
                case Card::Red:
                        //SetConsoleTextAttribute(hConsole, 4);
                        outs << right << setw(12)<< "Red";
                        break;
                case Card::Yellow:
                        //SetConsoleTextAttribute(hConsole, 6);
                        outs << right << setw(12)<< "Yellow";
                        break;
                case Card::Green:
                        //SetConsoleTextAttribute(hConsole, 2);
                        outs << right << setw(12)<< "Green";
                        break;
                case Card::Blue:
                        //SetConsoleTextAttribute(hConsole, 1);
                        outs << right << setw(12)<< "Blue";
                        break;
                case Card::Wild:
                        //SetConsoleTextAttribute(hConsole, 5);
                        outs << right << setw(12)<< "Wild";
                        break;

        }
        return outs;
}