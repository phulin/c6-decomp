#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
inline int GameCore::Trade::Route::GetID() const { return m_iID; }
inline void GameCore::Trade::Route::SetFinalizing() { m_bFinalizing = true; }
namespace GameCore::Trade {
inline Player::UnitID Route::GetTraderUnit() const {
    return m_kTraderUnit;
}
}
namespace GameCore::Trade {
inline Player::CityID Route::GetOriginCity() const {
    return m_Origin;
}
}
namespace GameCore::Trade {
inline Player::CityID Route::GetDestinationCity() const {
    return m_Destination;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline int GameCore::Trade::Route::GetResourceAmountAttached() const { return m_iResourceQuantity; }
namespace GameCore::Trade {
inline FixedPoint Route::GetDestinationYieldBonus(YieldTypes yield) const {
    FixedPoint bonus(0);
    const auto index = static_cast<unsigned>(yield);
    if (index < m_axDestinationYields.size()) bonus += m_axDestinationYields[index];
    return bonus;
}
}
namespace GameCore::Trade {
inline AutoVariableString Route::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iID = %i, m_iStartTurn = %i, m_kTraderUnit.GetOwner() = %i, m_kTraderUnit.GetID() = %i, m_eResourceType = %i, m_iResourceQuantity = %i, m_Origin.GetOwner() = %i, m_Origin.GetID() = %i, m_Destination.GetOwner() = %i, m_Destination.GetID() = %i",
        m_iID, m_iStartTurn, m_kTraderUnit.GetOwner(), m_kTraderUnit.GetID(), m_eResourceType,
        m_iResourceQuantity, m_Origin.GetOwner(), m_Origin.GetID(), m_Destination.GetOwner(),
        m_Destination.GetID());
    return text;
}
}
