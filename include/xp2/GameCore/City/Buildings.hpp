#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Buildings {
public:
    // XP2 declaration 0x2863730
    ~Buildings();
    // XP2 declaration 0x2863c30
    GameCore::City::Buildings & operator=(const GameCore::City::Buildings & source);
    // XP2 declaration 0x2864f30
    void RestoreVisualState();
    // XP2 declaration 0x2865260
    void RestoreVisibility();
    // XP2 declaration 0x2865ee0
    bool CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork, GameCore::GreatWorkListIndex iTradedWork) const;
    // XP2 declaration 0x28682c0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    // XP2 declaration 0x28683a0
    bool HasGreatWorkInTile(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const;
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    xp2::Type<"Types::Vector<short, Types::LinearAlloc::Default<1, 0> >"> m_aiBuildingLoc;  // 0x8
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_abPillaged;  // 0x20
    xp2::Type<"Types::Vector<short, Types::LinearAlloc::Default<1, 0> >"> m_aeEraCreated;  // 0x38
    xp2::Type<"Types::Vector<short, Types::LinearAlloc::Default<1, 0> >"> m_aiNumUnitsSupported;  // 0x50
    GameCore::City::BuildingYieldModifierArray m_aYieldModifiers;  // 0x68
    GameCore::City::BuildingYieldModifierArray m_aYieldChanges;  // 0x80
    GameCore::City::BuildingYieldModifierArray m_aYieldChangesCityStates;  // 0x98
    GameCore::City::WonderYieldModifierArray m_aWonderYieldChanges;  // 0xb0
    GameCore::City::GreatWorkBuildingArray m_aGreatWorkBuildings;  // 0xc8
    GameCore::City::ExtraGreatWorkSlotsArray m_aExtraGreatWorks;  // 0xe0
    GameCore::City::YieldChangeFromFeaturesArray m_aYieldChangeFromFeatures;  // 0xf8
    GameCore::City::BuildingNameArray m_aBuildingNameOverrides;  // 0x110
};

} // namespace xp2::GameCore::City
