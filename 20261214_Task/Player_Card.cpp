#include "Player_Card.h"
#include"Card.h"
#include"Config_Card.h"

#include<iostream>
#include<utility>

Player_Card::~Player_Card() = default;
void Player_Card::ClearCards()
{
	hands.clear();
}

void Player_Card::AddCard(std::unique_ptr<Card> card)
{
	if (card == nullptr)
	{
		return;
	}

	hands.push_back(std::move(card));
}

void Player_Card::DisplayCardsWithName(const std::string& ownerName) const
{
	std::cout << ownerName << std::endl;

	for (const auto& card : hands)
	{
		card->Display();
	}

	std::cout << "合計点数: " << GetTotalPoint() << std::endl;
}

void Player_Card::DisplayCards() const
{
	DisplayCardsWithName("プレイヤーの手札:");
}

int Player_Card::GetTotalPoint() const
{
	int total = 0;
	int aceCount = 0;
	for (const auto& card : hands)
	{
		total += card->GetPoint();
		if (card->GetIsAce())
		{
			aceCount++;
		}

	}

	while (aceCount > 0 && total + (Config_Card::ACE_POINT_ELEVEN - Config_Card::ACE_POINT_ONE)
		<= Config_Card::BLACKJACK_POINT)
	{
		total += Config_Card::ACE_POINT_ELEVEN - Config_Card::ACE_POINT_ONE;
		aceCount--;
	}
	return total;
}