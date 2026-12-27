#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustBlockEntryUnitType final : public GameEffects::Effects::PlayerEffect {
    GameCore::UnitTypes m_eUnitType;
public:
    // XP2 declaration 0x23ce080
    static const char * GetTypeName();
    // XP2 declaration 0x23ce090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ce0d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ce140
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23ce160
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23ce180
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
