#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerAllAlliancesProvideSharedVis final : public GameEffects::Effects::PlayerEffect {
    bool m_bNoPenalties;
public:
    // XP2 declaration 0x23a59a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a59b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a59c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5a20
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a5a40
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
