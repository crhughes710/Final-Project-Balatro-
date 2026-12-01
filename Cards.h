#ifndef BALATRO_CARDS_H
#define BALATRO_CARDS_H
#include <string>
class Cards {
private:
    std::string m_suit;
    int m_rank;
public:
    Cards();
    Cards(std::string suit, int rank);

    int getRank() const;
    std::string getSuit() const;
    int calculateChips();

};
#endif //BALATRO_CARDS_H
