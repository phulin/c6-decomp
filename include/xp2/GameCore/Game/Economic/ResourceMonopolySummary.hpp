#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Economic {

class ResourceMonopolySummary {
public:
    // XP2 declaration 0x264d060
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    int m_iResourceAmount;  // 0x4
};

} // namespace xp2::GameCore::Game::Economic
