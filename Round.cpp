#include "Round.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include "Deck.h"
#include "Card.h"


Round::Round(int HS,int PH,int PD) {
    m_handSize = HS;
    m_handsLeft = PH;
    m_discardsLeft = PD;
    m_playerPoints = 0;
    m_tempPoints = 0;
    m_handType = " ";
}

int Round::startRound(Deck& deck,int points) {
    m_neededPoints = points;
    deck.shufflePlayerDeck();
    std::cout << "\n";
    while (m_playerPoints < m_neededPoints && m_handsLeft > 0) { // This is the main round loop that is ran until the round is over.
        displayStats();
        std::cout << "Hand: ";
        drawHand(deck);
        displayHand(m_hand);
        chooseCards();
    }
    if (m_playerPoints < m_neededPoints) { // Returning Zero means that zero dollars are made because of a loss.
        return 0;
    }
    else {
        return 3 + m_handsLeft;
    }
}

void Round::drawHand(Deck& deck) {
    while (m_hand.size() < m_handSize) { // A loop to draw cards to m_hand until it meats the players designated hand size.
        Card draw = deck.drawCard();
        m_hand.push_back(draw);
    }
}

void Round::displayStats() {
    std::cout << "[Hands: " << m_handsLeft << "] [Discards: " << m_discardsLeft << "] [Remaining Points: " << m_neededPoints-m_playerPoints << "]\n" << std::endl;
}

void Round::displayHand(std::vector<Card>& cards) {
    std::sort(cards.begin(), cards.end(), [](Card& a, Card& b) { // Sorts ranking from highest to lowest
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
            std::cout << "\u2665  "; // No library needed to implement suits, it was already in C++.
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
    std::cin.ignore();
    while (true) { // A loop meant handle any inputs that would be contrary to what is needed.
        std::cout << "Pick up to 5 cards to play (enter the cards number separated by spaces)" << std::endl;
        std::string line;
        std::getline(std::cin, line);
        std::stringstream ss(line);

        while (ss >> choice) {
            int index = choice - 1;

            if (index < 0 or index >= m_hand.size()) {
                std::cout << "Please pick a card inside your hand. Ignoring invalid choice: " << choice << "\n" << std::endl;
                continue;
            }
            if (std::find(m_chosenIndex.begin(), m_chosenIndex.end(), index) != m_chosenIndex.end()) {
                std::cout << "You can only pick the same card once. Ignoring duplicate choices: " << choice;
                continue;
            }
            if (m_chosenIndex.size() >= 5) {
                std::cout << "Can only play a max of 5 cards. Ignoring the extra inputs. " << std::endl;
                break;
            }
            m_chosenIndex.push_back(index); // These two pushes the information of the cards chosen to these variables to be sorted.
            m_chosenCards.push_back(m_hand[index]);
        }
        if (m_chosenCards.empty()) {
            std::cout << "No valid cards were selected.\n\n";
            continue;
        }
        std::cout << "----------------------------------------------------------------------------" << std::endl;
        break;
    }

    std::sort(m_chosenIndex.rbegin(), m_chosenIndex.rend()); // This sorts the indices.
    for (int idx : m_chosenIndex) { // Removes the cards from m_hand that were chosen.
        m_hand.erase(m_hand.begin() + idx);
    }
    m_chosenIndex.clear();

    displayStats();
    std::cout << "Chosen Hand: ";
    displayHand(m_chosenCards);
    m_handType = m_scoring.evaluateHand(std::vector(m_chosenCards));
    std::cout << m_handType << std::endl;
    m_tempPoints = m_scoring.calculateScoreThisHand(std::vector(m_chosenCards));

    while (true) { // While loop to once again catch any misinputs when choosing what to do with the chosen cards.
        std:: cout << "Please choose: [1. Play Chosen Cards] [2.Discard Chosen Cards] [3.Return to Hand]" << std::endl;
        std::cin >> actionChoice;
        if (actionChoice == "1") {
            m_chosenCards.clear();
            m_playerPoints = m_tempPoints + m_playerPoints;
            m_handsLeft --;
            break;
        }
        if (actionChoice == "2") {
            if (m_discardsLeft <= 0) { // In the event you choose to discard and your out of them, this catches it.
                std::cout << "You are out of discards. Please choose another option." << "\n" << std::endl;
                continue;
            }
            m_chosenCards.clear();
            m_discardsLeft--;
            break;
        }
        if (actionChoice == "3") {
            for (const Card& card : m_chosenCards) {
                m_hand.push_back(card);
            }
            m_chosenCards.clear();
            break;
        }
        else {
            std::cout << "Please choose a valid option." << std::endl;
        }
    }
    std::cout << "----------------------------------------------------------------------------" << std::endl;
}
