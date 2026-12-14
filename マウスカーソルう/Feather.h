#pragma once
class Feather
{
private:
	float X;
	float Y;

	float velocityX;
	float velocityY;

	float angle;
	float speed;

	int graph;

	bool alive;
public:
	Feather();

	void Initialize(
		int graphHandle,
		float startX,
		float startY,
		float targetX,
		float targetY,
		float angleOffset
	);

	void Update();
	void Draw();

	bool IsAlive() const;

	float GetX() const;
	float GetY() const;
	float GetRadius() const;
	void Kill();
};

