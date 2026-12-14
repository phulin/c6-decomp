#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Formations {
public:
    // XP2 declaration 0x2b04de0
    ~Formations();
private:
    GameCore::Player::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Player::Formations::FormationList"> m_kFormations;  // 0x8
};

} // namespace xp2::GameCore::Player
