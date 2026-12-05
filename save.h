#ifndef SAVE_H_
#define SAVE_H_

#include <optional>
#include <string>
#include <vector>

#include "resources_data.h"

struct SaveInfo {
	std::string path;
	std::string date;
	ResourcesData data;
};


std::string WriteSave(const ResourcesData& data, const std::string& old_path);
std::optional<ResourcesData> ReadSave(const std::string& path);
std::vector<SaveInfo> ListSaves();
void DeleteSave(const std::string& path);

#endif 