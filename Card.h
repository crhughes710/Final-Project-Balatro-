#ifndef BALATRO_CARDS_H
#define BALATRO_CARDS_H
#include <string>
class Card {
private:
    std::string m_suit;
    int m_rank;
public:
    Card();
    Card(std::string suit, int rank);
    
    int getRank() const;
    std::string getSuit() const;
    int calculateChips();

};
#endif //BALATRO_CARDS_H
