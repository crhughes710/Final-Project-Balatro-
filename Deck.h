#ifndef BALATRO_DECK_H
#define BALATRO_DECK_H

#include "Card.h"
#include <vector>

class Deck
{
private:
    std::vector<Card> m_playerDeck;
    std::vector<Card> m_masterDeck;
    std::vector<Card> m_discardPile;

    void shufflePlayerDeck();

public:
    Deck();
    std::vector<Card> getPlayerDeck();
    std::vector<Card> getMasterDeck();
    std::vector<Card> getDiscardPile();
    void removeCard(int index);
    Card drawCard();
    void resetDeck();
};

#endif

// m_playerDeck holds the cards available to draw.
// m_masterDeck holds the original 52 cards.
// m_discardPile holds the cards discarded by removeCard().