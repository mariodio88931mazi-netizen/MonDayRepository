#pragma once
#pragma once

#include<array>

namespace Config_Card
{
	//カードの設定

	constexpr int ACE_RANK = 1;
	constexpr int JACK_RANK = 11;
	constexpr int QUEEN_RANK = 12;
	constexpr int KING_RANK = 13;

	constexpr int CARD_RANK_MIN = 1;
	constexpr int CARD_RANK_MAX = 13;

	constexpr int ACE_POINT_ONE = 1;
	constexpr int ACE_POINT_ELEVEN = 11;

	constexpr int FACE_CARD_POINT = 10;

	//山札の設定
	constexpr int SUIT_COUNT = 4;
	constexpr int CARD_COUNT_PER_SUIT = 13;
	constexpr int DECK_SIZE = SUIT_COUNT * CARD_COUNT_PER_SUIT;

	//マークの名前
	inline constexpr std::array<const char*, SUIT_COUNT>
		SUIT_NAME =
	{
		"ハート","ダイヤ","クラブ","スペード"
	};

	//ゲーム設定
	constexpr int INITTAL_HAND_COUNT = 2;
	constexpr int BLACKJACK_POINT = 21;

	//ディーラーのカードを引く条件数値
	constexpr int DEALER_DRAW_LIMIT = 16;

	//プレイヤーの入力
	constexpr int CHOICE_HIT = 1;
	constexpr int CHOICE_STAND = 0;

}