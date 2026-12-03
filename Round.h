#include "Card.h"
#include "Deck.h"
#ifndef BALATRO_ROUND_H
#define BALATRO_ROUND_H


class Round {
private:
    std::vector<Card> m_hand;
    std::vector<Card> m_chosenCards;
    std::vector<int> m_chosenIndex;
    int choice;
    int m_handSize;
    int m_playerPoints;
    int m_neededPoints;
    int m_handsLeft;
    int m_discardsLeft;
    bool m_roundEnd;
    Deck m_deck;
public:
    Round(int,int,int,int,Deck&);
    void drawHand(Deck& deck);
    void startRound(Deck& deck);
    void displayHand(std::vector<Card>&);
    void chooseCards();
};


#endif //BALATRO_ROUND_H
