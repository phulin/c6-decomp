#pragma once

#include "Libraries.hpp"

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore {

struct ImprovementInitializationParameters {
    GameCore::ImprovementTypes m_eType;
    GameCore::PlayerTypes m_eBuilder;
    GameCore::DirectionTypes m_eDirection;
    bool m_bFromCityTransfer;
    // XP2 declaration 0x28bcf70
    ImprovementInitializationParameters();
    // XP2 declaration 0x2525e80
    ImprovementInitializationParameters(GameCore::ImprovementTypes eType);
    ImprovementInitializationParameters(GameCore::ImprovementTypes, GameCore::PlayerTypes);
    ImprovementInitializationParameters(GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes);
    // XP2 declaration 0x2a3ddc0
    ImprovementInitializationParameters(GameCore::ImprovementTypes eType, GameCore::PlayerTypes eBuilder, GameCore::DirectionTypes eDirection, bool bFromCityTransfer);
};

} // namespace GameCore
