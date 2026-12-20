
#pragma once

class SwordCamera
{
private:
    float zoom;          // 現在のズーム倍率
    float targetZoom;    // 目標のズーム倍率

    float x;             // カメラの中心X座標
    float y;             // カメラの中心Y座標

    bool zooming;        // ズーム中かどうか

    float targetX;       // ターゲットのX座標
    float targetY;       //  " Y座標

public:
    SwordCamera();

    void Initialize();

    // ズーム開始
    void StartZoom(float targetX, float targetY);

    // カメラ更新
    void Update();

    // ズーム倍率取得
    float GetZoom() const;

    // カメラ座標取得
    float GetX() const;
    float GetY() const;

    // ズーム中か確認
    bool IsZooming() const;

    // ズーム終了
    void EndZoom();
};
