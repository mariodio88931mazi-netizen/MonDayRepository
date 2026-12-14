#pragma once
#include <vector>
#include <memory>
#include <string>

class Card;

class Player_Card
{
private:
    std::vector<std::unique_ptr<Card>> hands;

protected:
    void DisplayCardsWithName(const std::string& ownerName) const;

public:
    ~Player_Card();

    void AddCard(std::unique_ptr<Card> card);
    void DisplayCards() const;
    int GetTotalPoint() const;
    void ClearCards();
};