#include <iostream>
#include <vector>
#include <memory>
#include "Enemy.h"
#include "Config.h"

int main()
{
    // “G‚ğ3‘Ì¶¬
    std::vector<std::shared_ptr<Enemy>> enemies;

    for (int i = ENEMY_MIN; i < ENEMY_MAX; i++)
    {
        enemies.push_back(
            std::make_shared<Enemy>()
        );
    }

    // ƒQ[ƒ€ŠJn
    std::cout << "===== ƒQ[ƒ€ŠJn ====="
        << std::endl;

    while (true)
    {
        int number;

        // “Gˆê——
        std::cout << "\n===== “G‚ÌHP ====="
            << std::endl;

        for (int i = 0; i < enemies.size(); i++)
        {
            std::cout << "“GF" << i + 1 << std::endl;

            if (enemies[i]->IsAlive())
            {
                std::cout << "HP "
                    << enemies[i]->GetHp()
                    << std::endl;
            }
            else
            {
                std::cout << "Œ‚”jÏ‚İ"
                    << std::endl;
            }
        }

        // ¶‘¶Šm”F
        bool allDied = true;

        for (const auto& enemy : enemies)
        {
            if (enemy->IsAlive())
            {
                allDied = false;
                break;
            }
        }

        if (allDied)
        {
            break;
        }

        // UŒ‚‘ÎÛ‚ğ“ü—Í
        std::cout << "\nUŒ‚‚·‚é“G‚ğ‘I‘ğ‚µ‚Ä‚­‚¾‚³‚¢i1`3jF";
        std::cin >> number;

        // “ü—Í”Ô†‚ÌŠm”F
        if (number < INPUT_MIN || number > INPUT_MAX)
        {
            std::cout << "ƒGƒ‰[F1`3‚ğ“ü—Í‚µ‚Ä‚­‚¾‚³‚¢B"
                << std::endl;
            continue;
        }

        // Œ‚”jÏ‚İ‚©Šm”F
        if (!enemies[number - 1]->IsAlive())
        {
            std::cout << "‚»‚Ì“G‚ÍŠù‚ÉŒ‚”j‚³‚ê‚Ä‚¢‚Ü‚·I"
                << std::endl;
            continue;
        }

        // 30ƒ_ƒ[ƒW‚ğ—^‚¦‚é
        enemies[number - 1]->Damage(DAMAGE);

        // UŒ‚Œã‚ÌHP•\¦
        std::cout << "\n===== UŒ‚Œã‚ÌHP ====="
            << std::endl;

        for (int i = 0; i < enemies.size(); i++)
        {
            std::cout << "“GF" << i + 1
                << enemies[i]->GetHp()
                << std::endl;
        }
    }

    // ƒQ[ƒ€I—¹
    std::cout << "\n===== GAME CLEAR! ====="
        << std::endl;

    return 0;
}