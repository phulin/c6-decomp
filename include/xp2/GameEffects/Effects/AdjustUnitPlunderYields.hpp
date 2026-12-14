#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPlunderYields : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235a050
    static const char * GetTypeName();
    // XP2 declaration 0x235a060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24334b0
    virtual ~AdjustUnitPlunderYields();
    // XP2 declaration 0x24c4ea0
    AdjustUnitPlunderYields();
private:
    int m_Amount;  // 0x8
    GameCore::TerritoryTypes m_Territory;  // 0xc
};

} // namespace xp2::GameEffects::Effects
