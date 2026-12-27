#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class InitialItemsOverrides; }
namespace GameCore::Interfaces { class IScriptSystem1; }

namespace GameCore::Map {

struct GetGameInitialItemsOverridesArgs {
    GameCore::Interfaces::IScriptSystem1 * pkScriptSystem;
    GameCore::Game::InitialItemsOverrides * pkOverrides;
    bool bSuccess;
};

} // namespace GameCore::Map
