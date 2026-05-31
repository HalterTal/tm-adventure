#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include "menu.h"
#include "Settings.h"
#include "utils.h"
#include "Sound.h"

static std::vector<std::string> BuildMenuOptions()
{
    std::vector<std::string> options;
    options.emplace_back("Start a new game");
    options.emplace_back("Instructions and controls");
    options.emplace_back(std::string("Colors: ") + (gSettings.useColors ? "[X]" : "[ ]"));
    options.emplace_back(std::string("Sound: ") + (gSettings.useSound ? "[X]" : "[ ]"));
    options.emplace_back("Exit");
    return options;
}

static void DrawMenu(int selected)
{
    clearScreen();
    hideCursor();
    const int startX = 10;
    const int startY = 5;

    const auto options = BuildMenuOptions();
    for (size_t i = 0; i < options.size(); ++i)
    {
        gotoxy(startX, startY + (int)i);
        if ((int)i == selected) std::cout << "> " << options[i];
        else std::cout << "  " << options[i];
    }
    gotoxy(startX, startY + (int)options.size() + 1);
    std::cout << "Use arrow keys, Enter, 1, 8, 9, or Esc.";
}

static void PrintInstructionScreen()
{
    clearScreen();
    gotoxy(0, 0);
    std::cout << "Instructions and Controls\n";
    std::cout << "=========================\n\n";
    std::cout << "Player 1 movement: W = up, A = left, S = down, D = right, X = stay\n";
    std::cout << "Player 1 action:   E = drop the currently held item\n\n";
    std::cout << "Player 2 movement: I = up, J = left, K = down, L = right, M = stay\n";
    std::cout << "Player 2 action:   O = drop the currently held item\n\n";
    std::cout << "General controls:  H = pause, Esc = quit to the menu\n";
    std::cout << "\nPress any key to return to the menu.";
    _getch();
}

MenuOptions runMenu()
{
    int selected = 0;
    while (true) {
        const auto options = BuildMenuOptions();
        DrawMenu(selected);
        int ch = _getch();
        if (ch == 224 || ch == 0) { // arrow keys
            int code = _getch();
            if (code == 72) { // up
                selected = (selected - 1 + (int)options.size()) % (int)options.size();
                Sound::TickMenuNav();
            } else if (code == 80) { // down
                selected = (selected + 1) % (int)options.size();
                Sound::TickMenuNav();
            }
        } else if (ch == 13) { // Enter
            if (selected == 0) { Sound::TickMenuSelect(); return MENU_START; }
            if (selected == 1) { Sound::TickMenuSelect(); PrintInstructionScreen(); continue; }
            if (selected == 2) { gSettings.useColors = !gSettings.useColors; Sound::TickMenuToggle(); continue; }
            if (selected == 3) { gSettings.useSound  = !gSettings.useSound;  Sound::TickMenuToggle(); continue; }
            Sound::TickMenuSelect();
            return MENU_EXIT;
        } else if (ch == 27) { // ESC
            return MENU_EXIT;
        } else if (ch == '1') {
            Sound::TickMenuSelect();
            return MENU_START;
        } else if (ch == '8') {
            Sound::TickMenuSelect();
            PrintInstructionScreen();
        } else if (ch == '9') {
            Sound::TickMenuSelect();
            return MENU_EXIT;
        }
    }
}
















