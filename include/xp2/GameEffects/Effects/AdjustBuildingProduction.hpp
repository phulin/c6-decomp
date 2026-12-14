#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustBuildingProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2344f80
    static const char * GetTypeName();
    // XP2 declaration 0x2344f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431050
    // XP2 declaration 0x2431080
    virtual ~AdjustBuildingProduction();
    // XP2 declaration 0x246e630
    AdjustBuildingProduction();
private:
    xp2::Type<"Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >"> m_Buildings;  // 0x8
    int m_ProductionModifier;  // 0x20
    xp2::Type<"Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0> >"> m_Districts;  // 0x28
};

} // namespace xp2::GameEffects::Effects
