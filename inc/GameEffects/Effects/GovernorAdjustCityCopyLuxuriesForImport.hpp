#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GovernorEffect.hpp"
#include "GameEffects/GovernorReference.hpp"

namespace GameEffects::Effects {

class GovernorAdjustCityCopyLuxuriesForImport final : public GameEffects::Effects::GovernorEffect {
    int iNumTokens;
public:
    // XP2 declaration 0x23ad9d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ad9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ad9f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ada00
    virtual bool Apply(GameEffects::GovernorReference object);
    // XP2 declaration 0x23ada70
    virtual bool Remove(GameEffects::GovernorReference object);
};

} // namespace GameEffects::Effects
