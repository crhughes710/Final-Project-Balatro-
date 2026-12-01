#ifndef BALATRO_CARDS_H
#define BALATRO_CARDS_H
#include <string>
class Card {
private:
    std::string m_suit;
    int m_rank;
public:
    /**
     *
     * @param suit Enter suit name (Heart, Club, Diamond, Spade)
     * @param rank It's rank [2-14]
     */
    Card(std::string suit, int rank);
    int getRank() const;
    std::string getSuit() const;
};
#endif //BALATRO_CARDS_H
