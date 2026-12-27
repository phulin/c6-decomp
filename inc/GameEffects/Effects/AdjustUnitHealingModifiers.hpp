#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/TerritoryTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitHealingModifiers final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    GameCore::TerritoryTypes m_Territory;
public:
    // XP2 declaration 0x2358160
    static const char * GetTypeName();
    // XP2 declaration 0x2358170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2358180
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23583b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23583d0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
