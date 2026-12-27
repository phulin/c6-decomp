#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitRaiding final : public GameEffects::Effects::UnitEffect {
    bool m_bCanRaid;
    int m_iRaidBonus;
public:
    // XP2 declaration 0x235ae40
    static const char * GetTypeName();
    // XP2 declaration 0x235ae50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235ae60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235af10
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235af50
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
