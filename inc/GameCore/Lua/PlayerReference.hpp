#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Lua {

class PlayerReference {
public:
    GameCore::PlayerTypes m_id;
    PlayerReference();
    PlayerReference(GameCore::PlayerTypes);
};

} // namespace GameCore::Lua
