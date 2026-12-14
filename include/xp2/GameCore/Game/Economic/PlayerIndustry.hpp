#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Economic {

class PlayerIndustry {
public:
    // XP2 declaration 0x264d0c0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::ResourceTypes m_eResource;  // 0x4
    bool m_bDisabled;  // 0x8
};

} // namespace xp2::GameCore::Game::Economic
