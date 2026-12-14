#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustActiveBuildingProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23446f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344710
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23447d0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2344810
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2430f70
    virtual ~AdjustActiveBuildingProduction();
    // XP2 declaration 0x246c050
    AdjustActiveBuildingProduction();
private:
    GameCore::BuildingTypes m_Building;  // 0x8
    int m_ProductionModifier;  // 0xc
};

} // namespace xp2::GameEffects::Effects
