#include "BalatroGame.h"
#include <iostream>
#include <memory>
#include "Player.h"
#include "RedDeckPlayer.h"
#include "GreenDeckPlayer.h"
#include "BlueDeckPlayer.h"
#include "Deck.h"
#include "Round.h"


BalatroGame::BalatroGame(){
    m_roundScores = {300,350,400,500,600,800};
    m_roundIndex = 0;
    m_roundIncome = 100;
    displayRules();
    chooseDeck();
    m_money = player->getPM();
    while (m_roundIncome != 0 && m_roundIndex < m_roundScores.size()) { // The game is looped here until a win or loss condition is met.
        std::cout << "Round " << m_roundIndex + 1 << std::endl;
        Round m_round(player->getHS(), player->getPH(), player->getPD()); // Constructs the Round class and inputs the decks chosen stats.
        m_roundIncome = m_round.startRound(m_deck, m_roundScores[m_roundIndex]); // The startRound() returns the roundIncome to be then calculated here.
        m_roundIndex++;
        if (m_roundIncome != 0) { // Chose to loop the roundIncome not being zero because the only reason it would be zero was if the player lost the round.
            calculateMoney();
            std::cout << *this << std::endl; // Operation Overload
        }
        else {
            std::cout << "You reached round " << m_roundIndex << ". Your final return is $" << m_money <<". Better luck next time!" << std::endl;
            std::cout << "----------------------------------------------------------------------------" << std::endl;
            return;
        }
    }
    std::cout << "Congratulations! You have beat Balatro Jr with a final return of $" << m_money << std::endl;
}


void BalatroGame::displayRules() {
    std::cout << "----------------------------------------------------------------------------\n"
              << "                         WELCOME TO BALATRO JR                              \n"
              << "----------------------------------------------------------------------------\n"
              << "OBJECTIVE:\n"
              << "  Beat all 6 rounds by reaching each round's target score before you run out\n"
              << "  of hands. Survive every round to win the game with the highest payout!\n\n"
              << "HOW EACH ROUND WORKS:\n"
              << "  1. DRAW: You draw cards from a standard 52-card deck up to your hand size.\n"
              << "  2. SELECT: Choose up to 5 cards from your hand to Play or Discard.\n"
              << "     - PLAY: Scores points based on the poker hand formed, then draws new\n"
              << "       cards to refill your hand. Uses 1 Hand.\n"
              << "     - DISCARD: Removes the selected cards and draws replacements without\n"
              << "       scoring. Uses 1 Discard.\n"
              << "  3. WINNING A ROUND: Reach or beat the target score before hitting 0 hands.\n"
              << "     - Earning Money: You earn $3 base income + $1 per unused hand, plus\n"
              << "       interest ($1 for every $5 you currently hold).\n"
              << "  4. GAME OVER: If you run out of hands before reaching the target score,\n"
              << "     your run ends immediately.\n\n"
              << "POKER HANDS (Weakest to Strongest):\n"
              << "  High Card -> Pair -> Two Pair -> Three of a Kind -> Straight -> Flush ->\n"
              << "  Full House -> Four of a Kind -> Straight Flush -> Royal Flush\n"
              << "----------------------------------------------------------------------------\n";
}


void BalatroGame::chooseDeck() {
    choice = "0"; //Choice uses strings as it was simplest way to have an else clause if there was a misinput.
    while (choice != "1" && choice != "2" && choice!= "3") {
        std::cout << "Please choose a deck.\n\n1.Red Deck: +1 Hand to play.\n2.Green Deck: Generates more money per round.\n3.Blue Deck: +1 Discards and +5 Starting Money." << std::endl;
        std::cout << "\n(Please input the decks number)\n";
        std::cin >> choice;
        if (choice == "1") {
            player = std::make_unique<RedDeckPlayer>();
        }
        else if (choice == "2") {
            player = std::make_unique<GreenDeckPlayer>();
        }
        else if (choice == "3") {
            player = std::make_unique<BlueDeckPlayer>();
        }
        else {
            std::cout << "Invalid choice. ";
            continue;
        }
        std::cout << "\nYou have chosen the " << player->getName() << " Deck. Goodluck!" << std::endl; // This is an example of polymorphism
        std::cout << "----------------------------------------------------------------------------" << std::endl;
    }
}

void BalatroGame::calculateMoney() { // End of round calculation
    m_interest = 0;
    if (player->applyInterest() == true) { // This is only a condition that would be true if the green deck was in play.
        m_interest = (m_money / 5) * 2;
    }
    if (player->applyInterest() == false) { // Every other deck
        m_interest = (m_money / 5);
    }
    m_money = m_money + m_interest + m_roundIncome;
}

std::ostream& operator<<(std::ostream& os, const BalatroGame& game) { // The << operator is being overloaded. The end of round income display.
    os << "+ Round Income: $" << 3 << "\n"
       << "+ Interest: $" << game.m_interest << "\n"
       << "+ Hands Remaining: $" << game.m_roundIncome - 3 << "\n"
       << "= Total Money: $" << game.m_money << "\n"
       << "----------------------------------------------------------------------------";
    return os;
}