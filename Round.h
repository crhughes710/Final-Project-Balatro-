#ifndef BALATRO_ROUND_H
#define BALATRO_ROUND_H
#include "Card.h"
#include "Deck.h"
#include "Scoring.h"

class Round {
private:
    std::vector<Card> m_hand;
    std::vector<Card> m_chosenCards;
    std::vector<int> m_chosenIndex;
    std::string m_handType;
    std::string actionChoice;
    int choice;
    int m_handSize;
    int m_playerPoints;
    int m_neededPoints;
    int m_tempPoints;
    int m_handsLeft;
    int m_discardsLeft;
    int m_roundMoney;
    Deck m_deck;
    Scoring m_scoring;
public:
    Round(int,int,int);
    int startRound(Deck& deck, int);
private:
    void drawHand(Deck& deck);
    void displayStats();
    void displayHand(std::vector<Card>&);
    void chooseCards();
};


#endif //BALATRO_ROUND_H
