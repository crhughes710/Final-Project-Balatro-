#include "GreenDeckPlayer.h"
#include <iostream>


GreenDeckPlayer::GreenDeckPlayer() {
    m_name = "Green";
    //m_handSize = 8;
    //m_playerHands = 4;
    //m_playerDiscards = 3;
}

bool GreenDeckPlayer::applyInterest() {
    return true; // This is the deck that accrues more interest.
}
