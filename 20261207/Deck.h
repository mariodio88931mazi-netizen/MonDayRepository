#pragma once
#include <vector>
#include <memory>
#include "Card.h"

class Deck
{
private:
    std::vector<std::unique_ptr<Card>> cards;

public:
    Deck();
    ~Deck();

    void CreateDeck();
    std::unique_ptr<Card> DrawCard();
    int GetCardCount();
};