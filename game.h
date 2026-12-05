#ifndef GAME_H_
#define GAME_H_

#include <string>

#include "resources_data.h"

struct PlayerDecision {
    int buy = 0;
    int sell = 0;
    int food = 0;
    int sow = 0;
};

class Game {
public:
    static Game NewGame();
    Game(ResourcesData data, std::string save_path)
        : data_(data), save_path_(std::move(save_path)) {
    }

    void Run();

private:
    enum class TurnResult { kContinue, kQuit, kLost };

    TurnResult Next();
    void PrintYearInfo() const;
    PlayerDecision AskDecision() const;
    bool IsValid(const PlayerDecision& d) const;
    bool SimulateYear(const PlayerDecision& d);
    void PrintFinalScore() const;

    ResourcesData data_;
    std::string save_path_;
};

#endif
