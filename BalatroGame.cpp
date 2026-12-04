#include "BalatroGame.h"
#include <iostream>
#include <memory>
#include "Player.h"
#include "RedDeckPlayer.h"
#include "GreenDeckPlayer.h"
#include "BlueDeckPlayer.h"
#include "Deck.h"
#include "Round.h"


BalatroGame::BalatroGame() {
    displayRules();
    chooseDeck();
    Deck m_deck;
    std::cout << "Round 1"<< std::endl;
    Round(player->getHS(),player->getPH(),player->getPD(),600,m_deck);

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
    std::cout << "\nYou have chosen the " << player->getName() << " Deck. Goodluck!\n" << std::endl; // This is an example of polymorphism
}