#ifndef BALATRO_SCORING_H
#define BALATRO_SCORING_H

#include <string>
#include <vector>
#include "Round.h"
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
private:
    std::string evaluateHand(std::vector<Card>);
};


#endif //BALATRO_SCORING_H
