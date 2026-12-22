#pragma once

class SwordExplosion
{
private:
    int graph;

    float x;
    float y;

    int frame;
    int frameCount;

    bool active;

public:
    void Initialize();

    void Start(
        int graphHandle,
        float startX,
        float startY
    );

    void Update();

    void Draw() const;

    bool IsActive() const;
};
