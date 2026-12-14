#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

class ImprovementInitializationParameters {
public:
    // XP2 declaration 0x28bcf70
    ImprovementInitializationParameters();
private:
    GameCore::ImprovementTypes m_eType;  // 0x0
    GameCore::PlayerTypes m_eBuilder;  // 0x4
    GameCore::DirectionTypes m_eDirection;  // 0x8
    bool m_bFromCityTransfer;  // 0xc
};

} // namespace xp2::GameCore
