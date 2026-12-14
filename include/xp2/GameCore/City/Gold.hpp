#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Gold {
public:
    // XP2 declaration 0x28882b0
    bool IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const;
    // XP2 declaration 0x2888360
    bool IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const;
    // XP2 declaration 0x28887b0
    int GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield, GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2888fc0
    bool CanPlaceUnitByHash(GameCore::HashID hID) const;
    // XP2 declaration 0x28890c0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiUnitCostModifier;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiBuildingCostModifier;  // 0x20
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiUnitFaithPurchaseEnabled;  // 0x38
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiBuildingFaithPurchaseEnabled;  // 0x50
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiDistrictCostModifier;  // 0x68
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiPlotCostTerrainModifier;  // 0x80
    int m_iPlotCostModifier;  // 0x98
    int m_iSiphonedGold;  // 0x9c
    bool m_bCanPurchaseDistricts;  // 0xa0
    int m_iGoldFromCitizens;  // 0xa4
};

} // namespace xp2::GameCore::City
