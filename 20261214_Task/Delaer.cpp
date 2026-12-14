#include "Delaer.h"
#include "Config_Card.h"
#include <iostream>

bool Delaer::ShouldDrawCard() const
{
    return GetTotalPoint() <= Config_Card::DEALER_DRAW_LIMIT;
}

void Delaer::DisplayCards() const
{
    DisplayCardsWithName("ディーラーの手札:");
}