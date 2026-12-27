#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/TerritoryTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitPlunderYields final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
    GameCore::TerritoryTypes m_Territory;
public:
    // XP2 declaration 0x235a050
    static const char * GetTypeName();
    // XP2 declaration 0x235a060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235a0f0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235a110
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
