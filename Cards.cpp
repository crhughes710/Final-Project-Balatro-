#include "Cards.h"

Cards::Cards()
{
    m_suit = "Hearts";
    m_rank = 2;
}

Cards::Cards(std::string suit, int rank)
{
    m_suit = suit;
    m_rank = rank;
}

int Cards::calculateChips()
{
    return m_rank;
}

std::string Cards::getSuit()
{
    return m_suit;
}

int Cards::getRank()
{
    return m_rank;
}

int Cards::calculateChips()
{
    return m_rank;
}

std::string Cards::getSuit()
{
    return m_suit;
}

int Cards::getRank()
{
    return m_rank;
}