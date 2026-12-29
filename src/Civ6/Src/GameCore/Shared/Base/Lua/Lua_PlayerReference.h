#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Lua {

class PlayerReference {
public:
    GameCore::PlayerTypes m_id;
    PlayerReference();
    PlayerReference(GameCore::PlayerTypes);
};

} // namespace GameCore::Lua
