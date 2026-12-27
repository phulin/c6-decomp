#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class IScriptSystem1; }
namespace GameCore::Map { class InitializationParameters; }

#include "GameCore/MapSizeTypes.hpp"

namespace GameCore::Map {

struct GetMapInitDataArgs {
    GameCore::Interfaces::IScriptSystem1 * pkScriptSystem;
    GameCore::Map::InitializationParameters * pkMapInitData;
    GameCore::MapSizeTypes eMapSize;
    bool bSuccess;
};

} // namespace GameCore::Map
