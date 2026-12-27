#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustDisableSettling final : public GameEffects::Effects::PlayerEffect {
    bool m_bDisable;
public:
    // XP2 declaration 0x23a4930
    static const char * GetTypeName();
    // XP2 declaration 0x23a4940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4950
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a49b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a49d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a4a00
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
