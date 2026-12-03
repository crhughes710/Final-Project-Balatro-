#include <vector>

#include "Card.h"
#ifndef BALATRO_DECK_H
#define BALATRO_DECK_H


class Deck {
private:
    std::vector<Card> m_playerDeck;
    std::vector<Card> m_masterDeck;
public:
    Deck();
    void shufflePlayerDeck();
    Card drawCard();
    void resetDeck();
    std::vector<Card>& getPlayerDeck();
};


#endif //BALATRO_DECK_H
