#include "Deck.h"
#include <algorithm>
#include <iostream>
#include <random>
#include "Card.h"

Deck::Deck() {
    std::vector<std::string> suit = {"Heart", "Diamond", "Club", "Spade"};
    for (size_t i = 0; i < suit.size(); i++) {
        for (int rank = 2; rank <= 14; rank++) {
            m_playerDeck.emplace_back(suit[i], rank);
        }
    }
    m_masterDeck = m_playerDeck;
}

void Deck::shufflePlayerDeck() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(m_playerDeck.begin(), m_playerDeck.end(), gen);
}

Card Deck::drawCard() {
    if (m_playerDeck.empty()) {
        m_playerDeck = m_masterDeck;
        shufflePlayerDeck();
    }
    Card topCard = m_playerDeck.back();
    m_playerDeck.pop_back();
    return topCard;
}

std::vector<Card>& Deck::getPlayerDeck() {
    return m_playerDeck;
}
