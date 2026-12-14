
#include "Game_Card.h"
#include "Config_Card.h"

#include <iostream>
#include <limits>

// ---------------------------------
// 賭け金の入力
// ---------------------------------
void Game_Card::BetChips()
{
    while (true)
    {
        std::cout << "\n現在の所持チップ: " << chips << "枚\n";
        std::cout << "賭けるチップの枚数を入力してください: ";

        std::cin >> bet;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "数字を入力してください。\n";
            continue;
        }

        if (bet <= 0 || bet > chips)
        {
            std::cout << "賭け金は1～" << chips
                << "枚の範囲で入力してください。\n";
            continue;
        }

        chips -= bet;

        std::cout << bet << "枚賭けました！\n";
        std::cout << "残りチップ: " << chips << "枚\n";

        break;
    }
}

// ---------------------------------
// チップの精算
// ---------------------------------
void Game_Card::SettleChips(int result)
{
    int reward = 0;

    if (result == 1)
    {
        // 通常勝利：2倍
        reward = bet * 2;
        std::cout << "通常勝利！賭け金の2倍を獲得！\n";
    }
    else if (result == 2)
    {
        // ブラックジャック：2.5倍（切り上げ）
        reward = (bet * 5 + 1) / 2;
        std::cout << "BLACKJACK！賭け金の2.5倍を獲得！\n";
    }
    else if (result == 0)
    {
        // 引き分け：賭け金を返却
        reward = bet;
        std::cout << "引き分け！賭け金が返却されます。\n";
    }
    else
    {
        // 敗北：返却なし
        reward = 0;
        std::cout << "敗北！賭け金は没収されました。\n";
    }

    chips += reward;

    std::cout << "獲得チップ: " << reward << "枚\n";
    std::cout << "現在の所持チップ: " << chips << "枚\n";
}

// ---------------------------------
// ゲーム初期化
// ---------------------------------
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

    // 最初の2枚でブラックジャックか判定
    playerBlackjack =
        player.GetTotalPoint() == Config_Card::BLACKJACK_POINT;

    dealerBlackjack =
        dealer.GetTotalPoint() == Config_Card::BLACKJACK_POINT;
}

// ---------------------------------
// プレイヤーのターン
// ---------------------------------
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
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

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

// ---------------------------------
// ディーラーのターン
// ---------------------------------
void Game_Card::DealerTurn()
{
    std::cout << "\n";
    std::cout << "=============================\n";
    std::cout << "       DEALER TURN\n";
    std::cout << "=============================\n";

    // ディーラーの現在の手札
    dealer.DisplayCards();

    while (dealer.ShouldDrawCard())
    {
        auto card = deck.DrawCard();

        if (card == nullptr)
        {
            std::cout << "山札が空です。" << std::endl;
            return;
        }

        dealer.AddCard(std::move(card));

        std::cout << "\nディーラーがカードを引きました！\n";

        dealer.DisplayCards();
    }

    std::cout << "\nディーラーはカードを引き終わりました。\n";
}

// ---------------------------------
// 勝敗判定
// ---------------------------------
void Game_Card::Juge()
{
    int playerTotal = player.GetTotalPoint();
    int dealerTotal = dealer.GetTotalPoint();

    player.DisplayCards();
    dealer.DisplayCards();

    std::cout << "\n";

    int result = -1;

    // 両者ブラックジャック
    if (playerBlackjack && dealerBlackjack)
    {
        std::cout << "両者ブラックジャック！引き分けです。\n";
        result = 0;
    }
    // プレイヤーのみブラックジャック
    else if (playerBlackjack)
    {
        std::cout << "プレイヤーのブラックジャック！\n";
        result = 2;
    }
    // ディーラーのみブラックジャック
    else if (dealerBlackjack)
    {
        std::cout << "ディーラーのブラックジャック！\n";
        result = -1;
    }
    else if (playerTotal > Config_Card::BLACKJACK_POINT)
    {
        std::cout << "プレイヤーがバーストしました。ディーラーの勝利です。\n";
        result = -1;
    }
    else if (dealerTotal > Config_Card::BLACKJACK_POINT)
    {
        std::cout << "ディーラーがバーストしました。プレイヤーの勝利です。\n";
        result = 1;
    }
    else if (playerTotal > dealerTotal)
    {
        std::cout << "プレイヤーの勝利です。\n";
        result = 1;
    }
    else if (playerTotal < dealerTotal)
    {
        std::cout << "ディーラーの勝利です。\n";
        result = -1;
    }
    else
    {
        std::cout << "引き分けです。\n";
        result = 0;
    }

    // チップ精算
    SettleChips(result);
}

// ---------------------------------
// ゲーム開始
// ---------------------------------

void Game_Card::StartGame()
{
    while (true)
    {
        std::cout << "=============================\n";
        std::cout << "=======BLACKJACK START=======\n";
        std::cout << "=============================\n";

        if (chips <= 0)
        {
            std::cout << "チップがありません。ゲーム終了です。\n";
            return;
        }

        // 賭け金を決める
        BetChips();

        // 前回の手札を削除
        player.ClearCards();
        dealer.ClearCards();

        // 山札を作り直す
        deck.CreateDeck();

        // ゲーム初期化（1回だけ！）
        InitializeGame();

        // どちらかが最初からブラックジャックなら
        // プレイヤーの追加ターンは行わない
        if (!playerBlackjack && !dealerBlackjack)
        {
            PlayerTurn();
        }

        if (!playerBlackjack &&
            !dealerBlackjack &&
            player.GetTotalPoint() <= Config_Card::BLACKJACK_POINT)
        {
            DealerTurn();
        }

        // 勝敗判定
        Juge();
    }
}

