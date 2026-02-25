//
// Created by Ben Norton on 2/22/26.
//

#include "Deck.h"

Deck::Deck() : Deck("standardDeck.csv") {
}

Deck::Deck(string filename) {
    deck = vector<Card>{};
    discard = vector<Card>{};
    ifstream fileIn;
    string stuff, val, temp;
    vector<string> row;
    cout << "Using " << filename << endl;
    filename = "../Decks/" + filename;
    fileIn.open(filename);
    while (fileIn && fileIn.peek() != EOF) {
        getline(fileIn, stuff);
        stringstream ds(stuff);
        while (getline(ds, val, ','))
        {
            row.push_back(val);
        }
        for (int i = 0; i < stoi(row[2]); ++i) {
            deck.push_back({Card(stoi(row[0]), stoi(row[1]))});
        }
        row.clear();

    }
    deck = cardShuffle(deck);
    discard.push_back(deck[deck.size()-1]);
    deck.pop_back();
    current = discard[0];

}


void Deck::playCard(Card& card) {
    discard.push_back(current);
    current = card;
}

int Deck::getNumCards() {
    return deck.size();
}

int Deck::getNumDiscards() {
    return discard.size();
}

Card Deck::getCurrent() const {
    return current;
}

void Deck::reshuffle(){
    // deck.insert(deck.end(), discard.begin(), discard.end());
    deck = cardShuffle(discard);
    Card temp = discard[discard.size() - 1];
    discard.clear();
    discard.push_back(temp);
    // shuffle(deck.begin(), deck.end(), default_random_engine(seed));
}

Card Deck::drawCard() {
    if (deck.empty() && discard.empty()) {
        //shuffle discard pile back into deck if deck is empty
        cout << "No more cards to draw!" << endl;
    } else if (deck.empty()){
        reshuffle();
    }

    Card drawnCard = deck.back(); // get the top card
    deck.pop_back(); // remove the card from the deck
    return drawnCard; // return the drawn card
}

string Deck::randomBinaryString() { // Ben's randomization method
    // Generate pseudorandom string of digits
    system_clock::time_point timePoint = system_clock::now(); // Read from system clock
    auto duration = timePoint.time_since_epoch(); // Convert timepoint to duration
    long digitSequence = duration.count() % 10000000000000; // Extract digits from duration, keep only most volatile ones
    string binStr;
    string tempStr;
    bool started;
    int digit;
    while (digitSequence > 0) {
        digit = digitSequence % 10;
        started = false;
        for (int i = 8; i >= 1; i /= 2) {
            if (digit & i) {
                tempStr += '1';
                started = true;
            }
            else {
                if (started) tempStr += '0';
            }
        }
        binStr += tempStr;
        tempStr = "";
        digitSequence /= 10;
    }
    return binStr;
}

vector<Card> Deck::cardShuffle(vector<Card> inputVec) {
        if (inputVec.size() <= 1) return inputVec;
        // Generate a random string of 0s and 1s
        string binStr = randomBinaryString();
        // Riffle shuffle eight times
        vector<Card> vec = inputVec;
        int n = vec.size();
        vector<Card> subVec1;
        vector<Card> subVec2;
        for (int i = 7; i > 0; --i) { // 7 shuffles
            // Split the deck in half
            for (int j = n/2; j > 0; --j) {
                subVec1.push_back(vec[vec.size()-1]);
                vec.pop_back();
            }
            while (!vec.empty()) {
                subVec2.push_back(vec[vec.size()-1]);
                vec.pop_back();
            }
            // Add packets of cards back to the big vector based on random digits
            int bit = 0;
            while (!subVec1.empty() || !subVec2.empty()) {
                if (bit >= binStr.size()) bit = 0;
                char goFirst = binStr[bit];
                if (goFirst == '0') { // subVec1 goes first
                    ++bit;
                    if (!subVec1.empty()) {
                        vec.push_back(subVec1[subVec1.size()-1]); // Push back one
                        subVec1.pop_back();
                    }
                    if (binStr[bit] == '0' && !subVec1.empty()) {
                        vec.push_back(subVec1[subVec1.size()-1]); // or two
                        subVec1.pop_back();
                    }
                    ++bit;
                    if (!subVec2.empty()) {
                        vec.push_back(subVec2[subVec2.size()-1]); // Push back one
                        subVec2.pop_back();
                    }
                    if (goFirst == '0' && !subVec2.empty()) {
                        vec.push_back(subVec2[subVec2.size()-1]); // or two
                        subVec2.pop_back();
                    }
                    ++bit;
                }
                else { // subVec2 goes first
                    ++bit;
                    if (!subVec2.empty()) {
                        vec.push_back(subVec2[subVec2.size()-1]); // Push back one
                        subVec2.pop_back();
                    }
                    if (binStr[bit] == '0' && !subVec2.empty()) {
                        vec.push_back(subVec2[subVec2.size()-1]); // or two
                        subVec2.pop_back();
                    }
                    ++bit;
                    if (!subVec1.empty()) {
                        vec.push_back(subVec1[subVec1.size()-1]); // Push back one
                        subVec1.pop_back();
                    }
                    if (binStr[bit] == '0' && !subVec1.empty()) {
                        vec.push_back(subVec1[subVec1.size()-1]); // or two
                        subVec1.pop_back();
                    }
                    ++bit;
                }
            }
            for (int k = 0; k < vec.size() / 4; ++k) {
                vec.push_back(vec[0]);
                vec.erase(vec.begin());
            }
        }

        return vec;

    }
