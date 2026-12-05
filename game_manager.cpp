// game_manager.cc
#include "game_manager.h"

#include <iostream>
#include <vector>

#include "game.h"
#include "input.h"

namespace {

    void PrintStartInfo() {
        std::cout << R"(
================================================
                   HAMMURABI
================================================

Greetings, mighty Hammurabi!
The gods have granted you rule over Babylon
for 10 years. Each year your advisor will report
on the state of the city and await your orders.

Your resources:
  - the people of the city,
  - acres of land,
  - bushels of wheat.

Each year you decide:
  - how much land to buy or sell (paid in wheat,
    the price changes every year);
  - how much wheat to give your people as food;
  - how many acres to sow for the next harvest.

Remember: hungry subjects die. If nearly half
of your people starve in a single year, you will
be overthrown. Harvests, rats, plague and new
settlers are in the hands of the gods, but a wise
ruler is ready for anything.

At the start of each year you may leave the throne:
your progress will be saved so you can return later.

May your reign be long and glorious!
================================================
)";
    }

}  // namespace

void GameManager::Run() {
    while (true) {
        std::cout << "\n=========== HAMMURABI ===========\n"
            << "1. Continue\n"
            << "2. New game\n"
            << "3. Load game\n"
            << "0. Exit\n";
        switch (ReadNonNegativeInt("> ")) {
        case 1: ContinueLastGame(); break;
        case 2: StartNewGame(); break;
        case 3: ShowLoadMenu(); break;
        case 0: return;
        default: std::cout << "Unknown option.\n";
        }
    }
}

void GameManager::StartNewGame() {
    PrintStartInfo();
    ReadLine("Press ENTER to continue...");
    Game game = Game::NewGame();
    game.Run();
}

void GameManager::ContinueLastGame() {
    std::vector<SaveInfo> saves = ListSaves();
    if (saves.empty()) {
        std::cout << "No saved games.\n";
        return;
    }
    Play(saves.front());
}

void GameManager::ShowLoadMenu() {
    std::vector<SaveInfo> saves = ListSaves();
    if (saves.empty()) {
        std::cout << "No saved games.\n";
        return;
    }

    for (size_t i = 0; i < saves.size(); ++i) {
        const ResourcesData& d = saves[i].data;
        std::cout << i + 1 << ". " << saves[i].date << " | year " << d.year
            << " | people " << d.people << " | wheat " << d.wheat
            << " | acres " << d.fields << '\n';
    }
    std::cout << "0. Back\n";

    int choice = ReadNonNegativeInt("> ");
    if (choice == 0 || choice > static_cast<int>(saves.size())) {
        return;
    }
    Play(saves[choice - 1]);
}

void GameManager::Play(const SaveInfo& save) {
    Game game(save.data, save.path);
    game.Run();
}