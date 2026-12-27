#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitAdvancedPillaging final : public GameEffects::Effects::UnitEffect {
    bool m_UseAdvancedPillaging;
public:
    // XP2 declaration 0x2355260
    static const char * GetTypeName();
    // XP2 declaration 0x2355270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355280
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23552e0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2355300
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
