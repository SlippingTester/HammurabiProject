#include <iostream>
#include <random>
#include "game.h"
#include "input.h"
#include "save.h"

namespace {
    constexpr int kAcresPerPerson = 10;
    constexpr int kWheatPerPerson = 20;
    constexpr double kMaxRatsShare = 0.07;
    constexpr double kMaxStarvedShare = 0.45;
    constexpr double kPlagueChance = 0.15;
    constexpr int kMaxArrivals = 50;
    constexpr int kTotalYears = 10;

    std::mt19937 rng{ std::random_device{}() };

    int RandomInt(int min, int max) {
        return std::uniform_int_distribution<int>(min, max)(rng);
    }

}


void Game::PrintFinalScore() const {
    double p = data_.starved_percent_sum / kTotalYears;
    double l = static_cast<double>(data_.fields) / data_.people;

    std::cout << "\nYour 10-year reign is over.\n"
        << "On average " << p << "% of the people starved each year.\n"
        << "There are " << l << " acres of land per person.\n\n";

    if (p > 33 && l < 7) {
        std::cout << "Due to your incompetence, the people rose in rebellion and "
            "drove you out of the city. Now you must drag out a miserable "
            "existence in exile.\n";
    }
    else if (p > 10 && l < 9) {
        std::cout << "You ruled with an iron hand, like Nero and Ivan the Terrible. "
            "The people sighed with relief, and no one wants to see you "
            "as ruler again.\n";
    }
    else if (p > 3 && l < 10) {
        std::cout << "You did quite well. You have your detractors, of course, but "
            "many would like to see you at the head of the city again.\n";
    }
    else {
        std::cout << "Fantastic! Charlemagne, Disraeli and Jefferson together "
            "could not have done better!\n";
    }
}


Game::TurnResult Game::Next() {
    PrintYearInfo();

    save_path_ = WriteSave(data_, save_path_);
    std::string answer =
        ReadLine("Press ENTER to continue or type 'q' to save and exit: ");
    if (answer == "q" || answer == "Q") {
        return TurnResult::kQuit;
    }

    PlayerDecision decision = AskDecision();
    if (!SimulateYear(decision)) {
        return TurnResult::kLost;
    }
    return TurnResult::kContinue;
}


PlayerDecision Game::AskDecision() const {
    while (true) {
        PlayerDecision d;
        d.buy = ReadNonNegativeInt("How many acres of land do you wish to buy? ");
        d.sell = ReadNonNegativeInt("How many acres of land do you wish to sell? ");
        d.food = ReadNonNegativeInt("How many bushels of wheat shall we eat? ");
        d.sow = ReadNonNegativeInt("How many acres of land shall we sow? ");

        if (IsValid(d)) {
            return d;
        }
        std::cout << "O my lord, have mercy on us! We have only "
            << data_.people << " people, " << data_.wheat
            << " bushels of wheat and " << data_.fields << " acres of land!\n";
    }
}


bool Game::IsValid(const PlayerDecision& decision) const {
    if (decision.sell > data_.fields) return false;

    int fields_after = data_.fields + decision.buy - decision.sell;
    int wheat_after = data_.wheat + (decision.sell - decision.buy) * data_.field_price;
    int seeds = (decision.sow + 1) / 2;

    return decision.food + seeds <= wheat_after &&
        decision.sow <= fields_after &&
        decision.sow <= data_.people * kAcresPerPerson;
}


Game Game::NewGame() {
    ResourcesData data;
    data.field_price = RandomInt(17, 26);
    return Game(data, "");
}


void Game::PrintYearInfo() const{
    std::cout << "\nMy lord, allow me to report:\n"
        << "in year " << data_.year << " of your exalted reign\n";

    if (data_.starved > 0) {
        std::cout << data_.starved << " people died of starvation;\n";
    }
    if (data_.arrived_people > 0) {
        std::cout << data_.arrived_people << " people came to our great city;\n";
    }
    if (data_.is_plague) {
        std::cout << "A plague wiped out half of the population;\n";
    }
    std::cout << "The city population is now " << data_.people << " people;\n";

    if (data_.year > 1) {
        std::cout << "We harvested " << data_.harvested_wheat << " bushels of wheat, "
            << data_.harvested_per_field << " bushels per acre;\n"
            << "Rats destroyed " << data_.destroyed_wheat
            << " bushels of wheat, leaving " << data_.wheat
            << " bushels in the storehouses;\n";
    }
    else {
        std::cout << "We have " << data_.wheat
            << " bushels of wheat in the storehouses;\n";
    }

    std::cout << "The city now occupies " << data_.fields << " acres;\n"
        << "1 acre of land costs " << data_.field_price << " bushels now.\n"
        << "What is your wish, my lord?\n";
}


bool Game::SimulateYear(const PlayerDecision& d) {
    // 1. Buy and sell land.
    data_.fields += d.buy - d.sell;
    data_.wheat += (d.sell - d.buy) * data_.field_price;

    // 2. Spend wheat on food and seeds.
    int seeds = (d.sow + 1) / 2;  // 0.5 bushel per acre, rounded up
    data_.wheat -= d.food + seeds;

    // 3. Harvest.
    data_.harvested_per_field = RandomInt(1, 6);
    data_.harvested_wheat = d.sow * data_.harvested_per_field;
    data_.wheat += data_.harvested_wheat;

    // 4. Rats (counted after the harvest).
    int max_rats = static_cast<int>(data_.wheat * kMaxRatsShare);
    data_.destroyed_wheat = RandomInt(0, max_rats);
    data_.wheat -= data_.destroyed_wheat;

    // 5. Starvation.
    int fed_people = d.food / kWheatPerPerson;
    data_.starved = std::max(0, data_.people - fed_people);
    double starved_share = static_cast<double>(data_.starved) / data_.people;
    data_.starved_percent_sum += starved_share * 100.0;

    if (starved_share > kMaxStarvedShare) {
        std::cout << "\n" << data_.starved << " people starved to death in one year!\n"
            << "The people rose up and overthrew you. Game over.\n";
        return false;
    }
    data_.people -= data_.starved;

    // 6. New settlers.
    int arrived = data_.starved / 2 +
        (5 - data_.harvested_per_field) * data_.wheat / 600 + 1;
    data_.arrived_people = std::clamp(arrived, 0, kMaxArrivals);
    data_.people += data_.arrived_people;

    // 7. Plague.
    data_.is_plague = std::bernoulli_distribution(kPlagueChance)(rng);
    if (data_.is_plague) {
        data_.people /= 2;
    }

    // 8. Everyone is dead.
    if (data_.people == 0) {
        std::cout << "\nThere is no one left in the city. Game over.\n";
        return false;
    }

    // 9. Prepare the next year.
    ++data_.year;
    data_.field_price = RandomInt(17, 26);
    return true;
}


void Game::Run() {
    while (data_.year <= kTotalYears) {
        switch (Next()) {
        case TurnResult::kContinue:
            break;
        case TurnResult::kQuit:
            std::cout << "Your progress has been saved. Farewell, my lord!\n";
            return;
        case TurnResult::kLost:
            DeleteSave(save_path_);
            return;
        }
    }
    PrintFinalScore();
    DeleteSave(save_path_);
}



