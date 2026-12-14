#pragma once

#include "xp2/types.hpp"
#include "c6/civics_commands/civics_commands.hpp"

#include <vector>

namespace GameCore::Cache::PlayerCulture::EventStream {

class Entry {
public:
    // XP2 declaration 0x27ccd60
    Entry();
    // XP2 declaration 0x27cd740
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Culture::Values m_kValues;  // 0x8
    std::vector<int> m_TurnsLeftForCivic;  // 0x148
};

} // namespace GameCore::Cache::PlayerCulture::EventStream
