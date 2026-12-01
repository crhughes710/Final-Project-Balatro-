#include "Card.h"

Card::Card()
{
    m_suit = "Hearts";
    m_rank = 2;
}

Card::Card(std::string suit, int rank)
{
    m_suit = suit;
    m_rank = rank;
}

int Card::calculateChips() {

}

std::string Card::getSuit() const
{
    return m_suit;
}

int Card::getRank() const
{
    return m_rank;
}