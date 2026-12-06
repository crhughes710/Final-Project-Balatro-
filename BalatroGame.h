#ifndef BALATRO_BALATROGAME_H
#define BALATRO_BALATROGAME_H
#include <memory>
#include <vector>
#include "Deck.h"
#include "Player.h"
#include "Round.h"


class BalatroGame {
private:
    int choice;
    int m_money;
    int m_roundIndex;
    std::unique_ptr<Player> player;
    std::vector<int> m_roundScores;
    bool m_gameOver;
    bool m_win;
    Deck m_deck;
    void displayRules();
    void chooseDeck();
    void calculateMoney();
    public:
    BalatroGame();


};


#endif //BALATRO_BALATROGAME_H
