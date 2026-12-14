#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class Instance {
public:
    // XP2 declaration 0x290e1b0
    // XP2 declaration 0x290e1c0
    virtual ~Instance();
private:
    GameCore::Diplomacy::Action::Types::Type m_eType;  // 0x8
    unsigned int m_eSubType;  // 0xc
    GameCore::PlayerTypes m_eFromPlayer;  // 0x10
    GameCore::PlayerTypes m_eToPlayer;  // 0x14
    unsigned int m_uiOptionFlags;  // 0x18
    GameCore::Diplomacy::AI::AiStateInformation m_xAiState;  // 0x1c
};

} // namespace xp2::GameCore::Diplomacy::Action
