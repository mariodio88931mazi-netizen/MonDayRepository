#pragma once

class ImageManager
{
public:
    // 画像を読み込む
    static bool Initialize();

    // 画像を解放する
    static void Finalize();

    // 剣画像
    static int GetSwordGraph();

    // 背景画像
    static int GetBackGround();

    // 敵：鳥画像
    static int GetBirdGraph(int index);

    // ボス：鷹画像
    static int GetHawkGraph();

    // ボス：羽
    static int GetFeaTherGraph();

	// 剣が光る時の画像
	static int GetBlueLightGraph();

    // エフェクト画像
    static int GetEffectGraph(int index);
    static int GetEffectMax();

    // タイトルロゴ画像
    static int GetTitleGraph();

    // ゲームオーバー画像
    static int GetGameOverGraph();

    // 爆発
    static int GetSwordExplosionGraph();

    // マウスアイコン画像
    static int GetMouseIcon();

    // 裏ボス
    static int GetUrabosu();
};