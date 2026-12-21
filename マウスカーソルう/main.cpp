
#include "DxLib.h"
#include "Game.h"
#include "Scene.h"

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    SetGraphMode(1920, 1080, 32);
    SetWindowText("FrySord!");
    ChangeWindowMode(TRUE);

    if (DxLib_Init() == -1)
    {
        return -1;
    }

    SetDrawScreen(DX_SCREEN_BACK);

    if (!GameInitialize())
    {
        DxLib_End();
        return -1;
    }

    // åªç›ÇÃÉVÅ[Éì
    Scene currentScene = Start;

    bool oldEnter = false;
    int oldMouseInput = 0;

    while (ProcessMessage() == 0 &&
        CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        ClearDrawScreen();

        bool enter = CheckHitKey(KEY_INPUT_RETURN) != 0;
        bool enterPressed = enter && !oldEnter;
        oldEnter = enter;

        switch (currentScene)
        {
        case Start:
        {
            StartScene();

            int mouseX, mouseY;
            GetMousePoint(&mouseX, &mouseY);

            int mouseInput = GetMouseInput();

            bool leftClick =
                (mouseInput & MOUSE_INPUT_LEFT) != 0;

            bool clickPressed = leftClick && !(
                (oldMouseInput & MOUSE_INPUT_LEFT) != 0
                );

            if (clickPressed)
            {
                int button = GetTitleButton(mouseX, mouseY);

                if (button == 1)
                {
                    currentScene = Game;
                }
                else if (button == 2)
                {
                    currentScene = Settings;
                }
            }

            oldMouseInput = mouseInput;

            break;
        }

        case Settings:
        {
            SettingsScene();

            int mouseX, mouseY;
            GetMousePoint(&mouseX, &mouseY);

            int mouseInput = GetMouseInput();

            bool leftClick =
                (mouseInput & MOUSE_INPUT_LEFT) != 0;

            bool clickPressed = leftClick &&
                !(oldMouseInput & MOUSE_INPUT_LEFT);

            if (clickPressed)
            {
                int button = GetSettingsButton(mouseX, mouseY);

                if (button == 1)
                {
                    mouseSensitivity = 0.5f;
                }
                else if (button == 2)
                {
                    mouseSensitivity = 1.0f;
                }
                else if (button == 3)
                {
                    mouseSensitivity = 1.5f;
                }
                else if (button == 4)
                {
                    currentScene = Start;
                }
            }

            oldMouseInput = mouseInput;

            break;
        }

            break;

        case Game:
            SetMouseDispFlag(FALSE);

            if (IsGameOver())
            {
                GameOver();
            }
            else
            {
                GameUpdate();
                GameDraw();
            }

            break;

        case Init:
            break;

        case End:
            break;
        }

        ScreenFlip();
    }

    GameFinalize();

    DxLib_End();

    return 0;
}
