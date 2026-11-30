#pragma once
class ImageManager
{
public:
	// 画像を読み込む
	static bool Initialize();

	// 画像を開放する
	static void Finalize();

	// 剣 画像
	static int GetSwordGraph();
\
	// 背景　画像
	static int GetBackGround();

	/// <summary>
	/// 敵：鳥　画像
	/// </summary>
	/// <param name="index">画像番号(1～2)</param>
	/// <returns></returns>
	static int GetBirdGraph(int index);

	/// <summary>
	/// エフェクト　画像
	/// </summary>
	/// <param name="index">画像番号(1～5)</param>
	/// <returns></returns>
	static int GetEffectGraph(int index);

	// エフェクト　画像の数
	static int GetEffectMax();

	// タイトルロゴ　画像
	static int GetTitleGraph();

	// 必殺技がたまった時のマウスここを押してねっていう　画像
	static int GetMouseIcon();
};

