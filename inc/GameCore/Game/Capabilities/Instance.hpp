#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Capabilities { class PlayerAllowances; }

#include "GameCore/AllowanceTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Capabilities {

class Instance {
public:
    uint m_hType;
    const GameCore::Game::Capabilities::PlayerAllowances * m_pkPlayerAllowances;
    Instance();
    // XP2 declaration 0x2965ac0
    Instance(uint hType);
    Instance(uint, const GameCore::Game::Capabilities::PlayerAllowances *);
    // XP2 declaration 0x2965af0
    uint GetType() const;
    // XP2 declaration 0x2965b70
    GameCore::AllowanceTypes GetAllowance(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2965b00
    void SetAllowances(const GameCore::Game::Capabilities::PlayerAllowances * pkPlayerAllowances);
    // XP2 declaration 0x2966370
    bool operator<(const GameCore::Game::Capabilities::Instance & rhs) const;
};

} // namespace GameCore::Game::Capabilities
