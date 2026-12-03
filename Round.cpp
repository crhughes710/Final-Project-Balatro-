#include "Round.h"

#include <algorithm>
#include <iostream>

#include "Deck.h"
#include "Card.h"


Round::Round(int HS,int PH,int PD,int points, Deck& deck) {
    m_handSize = HS;
    m_handsLeft = PH;
    m_discardsLeft = PD;
    m_neededPoints = points;
    startRound(deck);
}

void Round::drawHand(Deck& deck) {
    while (m_hand.size() < m_handSize) {
        Card draw = deck.drawCard();
        m_hand.push_back(draw);
    }
    /*for (int i = 0; i < m_hand.size(); i++) {
        std::cout << m_hand[i].getRank() << " of " << m_hand[i].getSuit() << std::endl;
    }*/

}


void Round::startRound(Deck& deck) {
    deck.shufflePlayerDeck();
    drawHand(deck);
    displayHand(m_hand);
}

void Round::displayHand(std::vector<Card> cards) {
    std::sort(cards.begin(), cards.end(), [](Card& a, Card& b) {
        return a.getRank() > b.getRank();
    });
    for (int i = 0; i < cards.size(); i++) {
        std::cout << "[" << i+1 << "] ";
        if (cards[i].getRank() == 14) {
            std::cout  << "A";
        }
        if (cards[i].getRank() == 13) {
            std::cout << "K";
        }
        if (cards[i].getRank() == 12) {
            std::cout << "Q";
        }
        if (cards[i].getRank() == 11) {
            std::cout << "J";
        }
        if (cards[i].getRank() <= 10) {
            std::cout << cards[i].getRank();
        }
        if (cards[i].getSuit() == "Heart") {
            std::cout << "\u2665  ";
        }
        if (cards[i].getSuit() == "Club") {
            std::cout << "\u2663  ";
        }
        if (cards[i].getSuit() == "Spade") {
            std::cout << "\u2660  ";
        }
        if (cards[i].getSuit() == "Diamond") {
            std::cout << "\u2666  ";
        }
    }
}

void Round::chooseCards() {

}