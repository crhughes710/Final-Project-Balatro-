#include "Deck.h"
#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>

Deck::Deck()
{
    const std::string suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

    for (const std::string& suit : suits)
    {
        for (int rank = 2; rank <= 14; ++rank)
        {
            m_masterDeck.push_back(Card(suit, rank));
        }
    }
    resetDeck();
}
void Deck::shufflePlayerDeck()
{
    std::random_device seed;
    std::mt19937 generator(seed());
    std::shuffle(m_playerDeck.begin(), m_playerDeck.end(), generator);
}

std::vector<Card> Deck::getPlayerDeck()
{
    return m_playerDeck;
}

std::vector<Card> Deck::getMasterDeck()
{
    return m_masterDeck;
}

std::vector<Card> Deck::getDiscardPile()
{
    return m_discardPile;
}

void Deck::removeCard(int index)
{
    if (index < 0 || index >= static_cast<int>(m_playerDeck.size()))
    {
        throw std::out_of_range("Invalid card index");
    }

    m_discardPile.push_back(m_playerDeck[index]);
    m_playerDeck.erase(m_playerDeck.begin() + index);
}

Card Deck::drawCard()
{
    if (m_playerDeck.empty())
    {
        throw std::out_of_range("The deck is empty");
    }

    Card card = m_playerDeck.back();
    m_playerDeck.pop_back();
    return card;
}

void Deck::resetDeck()
{
    m_playerDeck = m_masterDeck;
    m_discardPile.clear();
    shufflePlayerDeck();
}

// The loops go through all 13 ranks for each of the four suits.
// Card(suit, rank) creates one card. push_back adds it to the master deck.
// The three getters each return a copy of their pile.
// removeCard(index) moves a card to the discard pile. The first position is 0.
// drawCard() takes the last card out of the player deck and returns it.
// resetDeck() restores all 52 cards, clears the discard pile, and shuffles the player deck.