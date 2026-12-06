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
    displayRules();
    chooseDeck();
    m_money = player->getPM();
    while (true) {
        std::cout << "Round " << m_roundIndex + 1 << std::endl;
        Round m_round(player->getHS(), player->getPH(), player->getPD());
        m_round.startRound(m_deck, m_roundScores[m_roundIndex]);
        m_roundIndex++;
    }
}

void BalatroGame::displayRules() {

}

void BalatroGame::chooseDeck() {
    std::cout << "Please choose a deck.\n\n1.Red Deck: +1 Hand to play.\n2.Green Deck: Generates more money per round.\n3.Blue Deck: +1 Discards and +5 Starting Money." << std::endl;
    std::cout << "\n(Please input the decks number)\n";
    std::cin >> choice;
    if (choice == 1) {
        player = std::make_unique<RedDeckPlayer>();
    }
    if (choice == 2) {
        player = std::make_unique<GreenDeckPlayer>();
    }
    if (choice == 3) {
        player = std::make_unique<BlueDeckPlayer>();
    }
    std::cout << "\nYou have chosen the " << player->getName() << " Deck. Goodluck!" << std::endl; // This is an example of polymorphism
    std::cout << "----------------------------------------------------------------------------" << std::endl;
}

void BalatroGame::calculateMoney() {

}
