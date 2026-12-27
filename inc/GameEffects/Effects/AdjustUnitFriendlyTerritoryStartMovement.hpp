#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitFriendlyTerritoryStartMovement final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x2357ad0
    static const char * GetTypeName();
    // XP2 declaration 0x2357ae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357af0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357b70
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357b90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
