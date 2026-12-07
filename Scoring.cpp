#include "Scoring.h"
#include <algorithm>
#include <iostream>
#include <map>

Scoring::Scoring() {
    m_scoreThisHand = 0;
    m_chips = 0;
    m_mult = 0;
    m_bestHand = "High Card";
}

struct HandValue {
    int chips;
    int mult;
};

int Scoring::calculateScoreThisHand(std::vector<Card> hand) {
    std::map<std::string, HandValue> handChart = {
        {"Royal Flush",     {100, 8}},
        {"Straight Flush",  {100, 8}},
        {"Four of a Kind",  {60, 7}},
        {"Full House",      {40, 4}},
        {"Flush",           {35, 4}},
        {"Straight",        {30, 4}},
        {"Three of a Kind", {30, 3}},
        {"Two Pair",        {20, 2}},
        {"Pair",            {10, 2}},
        {"High Card",       {10, 1}}
    };
    m_bestHand = evaluateHand(hand);
    HandValue base = handChart.at(m_bestHand);
    m_chips = base.chips;
    m_mult  = base.mult;

    int handValues = 0;
    for (const auto & card : hand) {
        if (card.getRank() == 1) {
            handValues += 14;
        } else {
            handValues += card.getRank();
        }
    }
    m_scoreThisHand = (m_chips + handValues) * m_mult;
    std::cout << "Chips: " << m_chips + handValues <<" * Mult: " << m_mult << " = " << m_scoreThisHand << " Points" << "\n\n";
    return m_scoreThisHand;
}

std::string Scoring::evaluateHand(std::vector<Card> hand) {
    std::vector<int> cardValues; // A vector containing the rank of each card
    for (int i = 0; i < hand.size(); i++) {
        int rank = hand[i].getRank();
        if (rank == 1) {
            rank = 14; // Default a Ace to 14
        }
        cardValues.push_back(rank); // Inserst the corresponding card's value
    }
    std::sort(cardValues.begin(), cardValues.end()); // Sorts lowest value to highest

    std::map<int, int> rankCounts; // How many times each rank appears
    for (int v : cardValues) {
        rankCounts[v]++;
    }

    std::vector<int> cardCounts; // If just a pair appears, only "2" is in the vector, "3, 2" for a full house etc
    for (auto& pair : rankCounts) {
        cardCounts.push_back(pair.second); // Adds  the amount of that card
    }
    std::sort(cardCounts.rbegin(), cardCounts.rend()); // Highest count first

    bool isFlush = (hand.size() == 5); // Default the flush to true and if any card suit does not match, false
    for (int i = 1; i < hand.size(); i++) {
        if (hand[i].getSuit() != hand[0].getSuit()) {
            isFlush = false;
        }
    }

    bool isStraight = false;
    if (cardValues.size() == 5) {
        if ((cardValues[4] - cardValues[0] == 4) && cardCounts.size() == 5) {
            isStraight = true;
        } else if (cardValues == std::vector<int>{2,3,4,5,14}) { // Manual check for A = 1
            isStraight = true;
        }
    }

    // Check from best to worst
    if (isStraight && isFlush && cardValues[0] == 10) return "Royal Flush";
    if (isStraight && isFlush) return "Straight Flush";
    if (cardCounts[0] == 4) return "Four of a Kind";
    if (cardCounts[0] == 3 && cardCounts.size() > 1 && cardCounts[1] == 2) return "Full House";
    if (isFlush) return "Flush";
    if (isStraight) return "Straight";
    if (cardCounts[0] == 3) return "Three of a Kind";
    if (cardCounts[0] == 2 && cardCounts.size() > 1 && cardCounts[1] == 2) return "Two Pair";
    if (cardCounts[0] == 2) return "Pair";
    return "High Card";
}
