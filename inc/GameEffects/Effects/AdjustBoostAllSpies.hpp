#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustBoostAllSpies final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
    bool m_bDefense;
public:
    // XP2 declaration 0x23ce190
    static const char * GetTypeName();
    // XP2 declaration 0x23ce1a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ce1b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ce270
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23ce2b0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
