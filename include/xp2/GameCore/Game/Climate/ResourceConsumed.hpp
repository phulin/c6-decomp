#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

class ResourceConsumed {
public:
    // XP2 declaration 0x2730940
    GameCore::Game::Climate::ResourceConsumed & operator=(const GameCore::Game::Climate::ResourceConsumed &);
    // XP2 declaration 0x273a1a0
    ResourceConsumed();
    // XP2 declaration 0x273a300
    GameCore::Game::Climate::ResourceConsumed & operator=(GameCore::Game::Climate::ResourceConsumed &&);
    // XP2 declaration 0x2974fe0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::ResourceTypes m_eResource;  // 0x4
    GameCore::FixedPoint m_xAmount;  // 0x8
    GameCore::FixedPoint m_xLastTurnAmount;  // 0xc
    GameCore::FixedPoint m_xRawAmount;  // 0x10
    GameCore::FixedPoint m_xRawLastTurnAmount;  // 0x14
};

} // namespace xp2::GameCore::Game::Climate
