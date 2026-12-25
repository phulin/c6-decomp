#pragma once
// What Civ6 tells GameCore about itself. One player, one thread, no screen.
#include <string>

namespace GameCore::Interfaces { class IEngineUtility1; }

GameCore::Interfaces::IEngineUtility1* CreateEngine(std::string gameplay, std::string configuration);
