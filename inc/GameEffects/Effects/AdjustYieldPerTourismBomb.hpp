#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustYieldPerTourismBomb final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
    GameCore::YieldTypes m_eYieldType;
public:
    // XP2 declaration 0x23d89a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d89b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d89c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d8a80
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d8aa0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
