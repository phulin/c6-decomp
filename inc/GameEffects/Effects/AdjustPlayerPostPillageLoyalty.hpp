#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerPostPillageLoyalty final : public GameEffects::Effects::PlayerEffect {
    int m_iDelta;
    bool m_bAffectLocal;
public:
    // XP2 declaration 0x23a7d20
    static const char * GetTypeName();
    // XP2 declaration 0x23a7d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a7dd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7e80
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a7ec0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
