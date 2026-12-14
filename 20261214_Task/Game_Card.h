
#pragma once
#include "Deck.h"
#include "Delaer.h"
#include "Player_Card.h"

class Game_Card
{
private:
    Deck deck;
    Delaer dealer;
    Player_Card player;

    // チップ管理
    int chips = 20;
    int bet = 0;

    // 最初の2枚でブラックジャックか
    bool playerBlackjack = false;
    bool dealerBlackjack = false;

    void InitializeGame();
    void PlayerTurn();
    void DealerTurn();
    void Juge();

    // チップ関連
    void BetChips();
    void SettleChips(int result);

public:
    void StartGame();
};
