#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Player {

struct CapturedSpy {
    GameCore::PlayerTypes m_eOwningPlayer;
    uint m_eUnitTypeHash;
    int m_iNameIndex;
    int m_iLevel;
    GameCore::UnitPromotionTypes m_ePromotion;
    ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > m_ePromotions;
    // XP2 declaration 0x2af4c80
    CapturedSpy();
    // XP2 declaration 0x2af5290
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
