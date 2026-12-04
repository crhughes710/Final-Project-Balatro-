#ifndef BALATRO_SCORING_H
#define BALATRO_SCORING_H

#include <string>
#include <vector>
#include "Card.h"

class Scoring{
private:
    int m_scoreThisHand;
    int m_chips;
    int m_mult;
    std::string m_bestHand;
public:
    Scoring();
    int calculateScoreThisHand(std::vector<Card>);
    std::string evaluateHand(std::vector<Card>);
};


#endif //BALATRO_SCORING_H
