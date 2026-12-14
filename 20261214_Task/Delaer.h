#pragma once
#include "Player_Card.h"

class Delaer : public Player_Card
{
public:
    bool ShouldDrawCard() const;

    void DisplayCards() const;
};

