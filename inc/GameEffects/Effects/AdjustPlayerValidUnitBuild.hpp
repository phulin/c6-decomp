#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerValidUnitBuild final : public GameEffects::Effects::PlayerEffect {
    GameCore::UnitTypes m_Unit;
public:
    // XP2 declaration 0x2352300
    static const char * GetTypeName();
    // XP2 declaration 0x2352310
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352320
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352390
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23523b0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
