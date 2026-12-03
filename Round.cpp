#include "Round.h"

#include <algorithm>
#include <iostream>
#include <sstream>

#include "Deck.h"
#include "Card.h"


Round::Round(int HS,int PH,int PD,int points, Deck& deck) {
    m_handSize = HS;
    m_handsLeft = PH;
    m_discardsLeft = PD;
    m_neededPoints = points;
    m_playerPoints = 0;
    deck.shufflePlayerDeck();
    startRound(deck);
}

void Round::startRound(Deck& deck) {
    while (m_playerPoints <= m_neededPoints && m_handsLeft > 0) {
        drawHand(deck);
        displayHand(m_hand);
        chooseCards();
    }
}

void Round::drawHand(Deck& deck) {
    while (m_hand.size() < m_handSize) {
        Card draw = deck.drawCard();
        m_hand.push_back(draw);
    }
}

void Round::displayHand(std::vector<Card>& cards) {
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
    std::cout << std::endl;
    std::cout << std::endl;
}

void Round::chooseCards() {
    std::cout << "Pick up to 5 cards to play (enter the cards number separated by spaces)" << std::endl;
    std::cin.ignore();
    std::string line;
    std::getline(std::cin, line);
    std::stringstream ss(line);

    while (ss >> choice) {
        int index = choice - 1;

        if (index < 0 or index >= m_hand.size()) {
            std::cout << "Please pick a card inside your hand. Ignoring invalid choice: " << choice << std::endl;
            continue;
        }
        if (std::find(m_chosenIndex.begin(), m_chosenIndex.end(), index) != m_chosenIndex.end()) {
            std::cout << "You can only pick the same card once. Ignoring duplicate choices: " << choice << std::endl;
            continue;
        }
        if (m_chosenIndex.size() >= 5) {
            std::cout << "Can only play a max of 5 cards. Ignoring the extra inputs. " << std::endl;
            break;
        }
        m_chosenIndex.push_back(index);
        m_chosenCards.push_back(m_hand[index]);
    }
    displayHand(m_chosenCards);

    std:: cout << "Please choose: [1. Play Chosen Cards] [2.Discard Chosen Cards] [3.Return to Hand]" << std::endl;
    std::cin >> choice;
    if (choice == 1) {

    }

}





























