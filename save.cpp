#define _CRT_SECURE_NO_WARNINGS
#include "save.h"

#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace fs = std::filesystem;

namespace {

    constexpr char kSaveDir[] = "saves";

    std::string CurrentTimestamp() {
        std::time_t now = std::time(nullptr);
        std::tm tm = *std::localtime(&now);
        std::ostringstream ss;
        ss << std::put_time(&tm, "%Y-%m-%d_%H-%M-%S");
        return ss.str();
    }

    // "saves/save_2026-12-05_13-44-10.txt" -> "2026-12-05 13:44:10"
    std::string DateFromPath(const fs::path& path) {
        std::string stem = path.stem().string(); 
        if (stem.size() != 24) return stem;
        std::string date = stem.substr(5, 10);
        std::string time = stem.substr(16, 8);
        std::replace(time.begin(), time.end(), '-', ':');
        return date + " " + time;
    }

} 

std::string WriteSave(const ResourcesData& d, const std::string& old_path) {
    fs::create_directories(kSaveDir);
    std::string path =
        std::string(kSaveDir) + "/save_" + CurrentTimestamp() + ".txt";

    std::ofstream out(path);
    out << d.year << ' ' << d.people << ' ' << d.wheat << ' ' << d.fields << ' '
        << d.field_price << ' ' << d.starved << ' ' << d.arrived_people << ' '
        << d.is_plague << ' ' << d.harvested_wheat << ' ' << d.harvested_per_field
        << ' ' << d.destroyed_wheat << ' ' << d.starved_percent_sum << '\n';
    out.close();

    if (path != old_path) {
        DeleteSave(old_path);
    }
    return path;
}

std::optional<ResourcesData> ReadSave(const std::string& path) {
    std::ifstream in(path);
    if (!in) return std::nullopt;

    ResourcesData d;
    in >> d.year >> d.people >> d.wheat >> d.fields >> d.field_price >>
        d.starved >> d.arrived_people >> d.is_plague >> d.harvested_wheat >>
        d.harvested_per_field >> d.destroyed_wheat >> d.starved_percent_sum;

    if (!in || d.year < 1 || d.year > 10 || d.people <= 0) {
        return std::nullopt;
    }
    return d;
}

std::vector<SaveInfo> ListSaves() {
    std::vector<SaveInfo> saves;
    if (!fs::exists(kSaveDir)) return saves;

    for (const fs::directory_entry& entry : fs::directory_iterator(kSaveDir)) {
        if (entry.path().extension() != ".txt") continue;
        std::optional<ResourcesData> data = ReadSave(entry.path().string());
        if (!data) continue;
        saves.push_back({ entry.path().string(), DateFromPath(entry.path()), *data });
    }

    std::sort(saves.begin(), saves.end(),
        [](const SaveInfo& a, const SaveInfo& b) { return a.path > b.path; });
    return saves;
}

void DeleteSave(const std::string& path) {
    if (path.empty()) return;
    std::error_code ec;
    fs::remove(path, ec);
}