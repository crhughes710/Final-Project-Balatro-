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

}

std::string Cards::getSuit() const
{
    return m_suit;
}

int Cards::getRank() const
{
    return m_rank;
}