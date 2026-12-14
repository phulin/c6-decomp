#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Culture {
public:
    // XP2 declaration 0x2882430
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    GameCore::FixedPoint m_xCulture;  // 0x8
    int m_iPlotsAcquired;  // 0xc
    int m_iPlotsAcquiredFromCulture;  // 0x10
    int m_iBorderExpansionModifier;  // 0x14
    int m_iExpendedGreatPersonTiles;  // 0x18
    int m_iNextBuyablePlot;  // 0x1c
    int m_iTourismPerFeature;  // 0x20
    int m_iLoyaltyFromGreatWorksCitizenModifier;  // 0x24
    bool m_bNoCultureBorderExpansion;  // 0x28
    GameCore::City::TourismModifierList m_aTourismModifiers;  // 0x30
    GameCore::EraTypes m_eMinEraEnhancedTourism;  // 0x50
    int m_iEnhancedTourismModifier;  // 0x54
    int m_iImprovementTourismModifier;  // 0x58
    int m_iNationalParkTourismModifier;  // 0x5c
    int m_iTourismFromGreenEnergyModifier;  // 0x60
    GameCore::City::GreatWorkYieldModifierList m_aGreatWorkYieldModifiers;  // 0x68
};

} // namespace xp2::GameCore::City
