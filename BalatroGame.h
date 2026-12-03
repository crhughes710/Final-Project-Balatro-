#ifndef BALATRO_BALATROGAME_H
#define BALATRO_BALATROGAME_H
#include <memory>
#include <vector>

#include "Deck.h"
#include "Player.h"


class BalatroGame {
private:
    int choice;
    std::unique_ptr<Player> player;
    std::vector<int> m_anteScores;
    bool m_gameOver;
    bool m_win;
    Deck m_deck;
    void displayRules();
    void chooseDeck();
    public:
    BalatroGame();
    int roundStart(int,int,int,int); // (HandSize, PlayerHands, PlayerDiscards,ScoreNeeded)


};


#endif //BALATRO_BALATROGAME_H
