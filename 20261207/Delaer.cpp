#include "Delaer.h"
#include "Config_Card.h"
bool Delaer::ShouldDrawCard() const
{
    return GetTotalPoint() <= Config_Card::DEALER_DRAW_LIMIT;
}
