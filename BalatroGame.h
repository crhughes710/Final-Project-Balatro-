#ifndef BALATRO_BALATROGAME_H
#define BALATRO_BALATROGAME_H
#include <memory>
#include <vector>
#include "Deck.h"
#include "Player.h"
#include "Round.h"


class BalatroGame {
private:
    std::string choice;
    int m_money;
    int m_roundIncome;
    int m_interest;
    int m_roundIndex;
    std::unique_ptr<Player> player;
    std::vector<int> m_roundScores;
    Deck m_deck;
    void displayRules();
    void chooseDeck();
    void calculateMoney();
    public:
    BalatroGame();
    friend std::ostream& operator<<(std::ostream& os, const BalatroGame& game);


};


#endif //BALATRO_BALATROGAME_H
