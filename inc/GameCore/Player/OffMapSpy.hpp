#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Player {

struct OffMapSpy {
    uint m_eUnitTypeHash;
    int m_iNameIndex;
    int m_iLevel;
    int m_iExperiencePoints;
    int m_iReturnTurn;
    uint m_aiController;
    GameCore::PlotCoord m_kReturnLocation;
    GameCore::PlayerTypes m_eReturnCityOwner;
    ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > m_ePromotions;
    GameCore::IDType m_iOldUnitID;
    // XP2 declaration 0x2af4a50
    OffMapSpy();
    // XP2 declaration 0x2af5340
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
