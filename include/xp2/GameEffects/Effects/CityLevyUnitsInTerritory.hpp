#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class CityLevyUnitsInTerritory : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235eec0
    static const char * GetTypeName();
    // XP2 declaration 0x235eed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433be0
    virtual ~CityLevyUnitsInTerritory();
    // XP2 declaration 0x24d2a70
    CityLevyUnitsInTerritory();
private:
    GameCore::UnitTypes m_eUnitType;  // 0x8
    int m_iTurnDuration;  // 0xc
};

} // namespace xp2::GameEffects::Effects
