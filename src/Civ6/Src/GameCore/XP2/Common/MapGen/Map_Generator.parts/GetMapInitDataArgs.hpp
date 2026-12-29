#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IScriptSystem1; }
namespace GameCore::Map { class InitializationParameters; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

struct GetMapInitDataArgs {
    GameCore::Interfaces::IScriptSystem1 * pkScriptSystem;
    GameCore::Map::InitializationParameters * pkMapInitData;
    GameCore::MapSizeTypes eMapSize;
    bool bSuccess;
};

} // namespace GameCore::Map
