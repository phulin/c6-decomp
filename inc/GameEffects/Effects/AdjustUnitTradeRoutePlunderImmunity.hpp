#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DomainTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitTradeRoutePlunderImmunity final : public GameEffects::Effects::UnitEffect {
    GameCore::DomainTypes m_DomainType;
public:
    // XP2 declaration 0x235bd10
    static const char * GetTypeName();
    // XP2 declaration 0x235bd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235bd30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235bde0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235be00
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
