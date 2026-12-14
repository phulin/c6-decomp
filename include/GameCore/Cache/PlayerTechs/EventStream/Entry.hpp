#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Player/Techs.hpp"

#include <vector>

namespace GameCore::Cache::PlayerTechs::EventStream {

// Implicit special members.
// Linux XP2 RVA 0x27edcc0 0x27ee6a0
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Techs::Values m_kValues;  // 0x8
    std::vector<int> m_TurnsLeftForTech;  // 0x100
};

} // namespace GameCore::Cache::PlayerTechs::EventStream
