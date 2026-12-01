#include "Card.h"

Card::Card(std::string suit, int rank)
{
    m_suit = suit;
    m_rank = rank;
}

std::string Card::getSuit() const
{
    return m_suit;
}

int Card::getRank() const
{
    return m_rank;
}