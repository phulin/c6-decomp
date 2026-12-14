#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Player/Techs.hpp"

#include <vector>

namespace GameCore::Cache::PlayerTechs::EventStream {

class Entry {
public:
    // XP2 declaration 0x27edcc0
    Entry();
    // XP2 declaration 0x27ee6a0
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Techs::Values m_kValues;  // 0x8
    std::vector<int> m_TurnsLeftForTech;  // 0x100
};

} // namespace GameCore::Cache::PlayerTechs::EventStream
