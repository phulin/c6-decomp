#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitTradeRoutePlunderImmunity : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235bd10
    static const char * GetTypeName();
    // XP2 declaration 0x235bd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24337c0
    virtual ~AdjustUnitTradeRoutePlunderImmunity();
    // XP2 declaration 0x24cab60
    AdjustUnitTradeRoutePlunderImmunity();
private:
    GameCore::DomainTypes m_DomainType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
