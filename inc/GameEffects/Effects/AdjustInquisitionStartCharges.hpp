#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustInquisitionStartCharges final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23a5500
    static const char * GetTypeName();
    // XP2 declaration 0x23a5510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5520
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a55b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a55d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a55f0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
