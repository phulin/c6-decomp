#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantUnitTerrainYield final : public GameEffects::Effects::UnitEffect {
    GameCore::TerrainTypes m_TerrainType;
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x236e590
    static const char * GetTypeName();
    // XP2 declaration 0x236e5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236e5b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236e6a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236e7a0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
