#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerPostCombatLoyalty final : public GameEffects::Effects::PlayerEffect {
    int m_iDelta;
    bool m_bAffectLocal;
    int m_iAdditionalGoldenAge;
public:
    // XP2 declaration 0x23a7a90
    static const char * GetTypeName();
    // XP2 declaration 0x23a7aa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a7b80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7c80
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a7cd0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
