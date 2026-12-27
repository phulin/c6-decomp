#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/RelicSource.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitRelicUponDeath final : public GameEffects::Effects::UnitEffect {
    GameCore::RelicSource m_eRelicSource;
public:
    // XP2 declaration 0x235afa0
    static const char * GetTypeName();
    // XP2 declaration 0x235afb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235afc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235b0c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235b0e0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
