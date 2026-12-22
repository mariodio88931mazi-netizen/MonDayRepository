
#pragma once

#include <vector>
#include <memory>

class Enemy;
class Sword;

Enemy* SwordCollision(
    Sword* sword,
    std::vector<std::unique_ptr<Enemy>>& enemies
);
