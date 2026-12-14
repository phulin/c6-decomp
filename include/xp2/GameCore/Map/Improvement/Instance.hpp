#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Improvement {

class Instance {
public:
    // XP2 declaration 0x2a3e760
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2a3e770
    GameCore::Map::Improvement::IDType GetID() const;
private:
    GameCore::Map::Plot::Instance * m_pkOwner;  // 0x0
};

} // namespace xp2::GameCore::Map::Improvement
