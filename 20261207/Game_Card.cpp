#include "Game_Card.h"
#include "Config_Card.h"

#include<iostream>
#include<limits>

void Game_Card::InitializeGame()
{
	std::cout << "GAMESTART" << std::endl;
	for (int i = 0; i < Config_Card::INITTAL_HAND_COUNT; i++)
	{
		player.AddCard(deck.DrawCard());
		dealer.AddCard(deck.DrawCard());
	}

	player.DisplayCards();
	dealer.DisplayCards();
}

void Game_Card::PlayerTurn()
{
	std::cout << "PLAYER TURN\n";

	while (true)
	{
		int total = player.GetTotalPoint();

		if (total > Config_Card::BLACKJACK_POINT)
		{
			std::cout << "Burst" << std::endl;
			return;
		}

		std::cout << "カードを引きますか？(1:引く, 0:引かない): ";
		std::cout << "入力:";
		int choice;
		std::cin >> choice;

		if (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "無効な入力です。" << std::endl;
			continue;
		}

		if (choice == Config_Card::CHOICE_HIT)
		{
			auto card = deck.DrawCard();

			if (card == nullptr)
			{
				std::cout << "山札が空です。" << std::endl;
				return;
			}
			player.AddCard(std::move(card));
			player.DisplayCards();
		}
		else if (choice == Config_Card::CHOICE_STAND)
		{
			std::cout << "カードを引くことをやめます。\n";
			return;
		}

		else
		{
			std::cout << "数字の入力に誤りがあります。\n";
		}

	}
}

void Game_Card::DealerTurn()
{
	std::cout << "ディーラーのターンです。" << std::endl;

	while (dealer.ShouldDrawCard())
	{
		auto card = deck.DrawCard();

		if (card == nullptr)
		{
			std::cout << "山札が空です。" << std::endl;
			return;
		}
		dealer.AddCard(std::move(card));
		std::cout << "ディーラーがカードを引きました。" << std::endl;
		dealer.DisplayCards();
	}
}

void Game_Card::Juge()
{
	int playerTotal = player.GetTotalPoint();
	int dealerTotal = dealer.GetTotalPoint();

	player.DisplayCards();
	dealer.DisplayCards();
	std::cout << "\n";


	if (playerTotal > Config_Card::BLACKJACK_POINT)
	{
		std::cout << "プレイヤーがバーストしました。ディーラーの勝利です。" << std::endl;
	}
	else if (dealerTotal > Config_Card::BLACKJACK_POINT)
	{
		std::cout << "ディーラーがバーストしました。プレイヤーの勝利です。" << std::endl;
	}
	else if (playerTotal > dealerTotal)
	{
		std::cout << "プレイヤーの勝利です。" << std::endl;
	}
	else if (playerTotal < dealerTotal)
	{
		std::cout << "ディーラーの勝利です。" << std::endl;
	}
	else
	{
		std::cout << "引き分けです。" << std::endl;
	}
}

void Game_Card::StartGame()
{
	std::cout << "=============================\n";
	std::cout << "=======BLACKJACK START=======\n";
	std::cout << "=============================\n";


	deck.CreateDeck();
	InitializeGame();
	PlayerTurn();
	if (player.GetTotalPoint() <= Config_Card::BLACKJACK_POINT)
	{
		DealerTurn();
	}
	Juge();
}
