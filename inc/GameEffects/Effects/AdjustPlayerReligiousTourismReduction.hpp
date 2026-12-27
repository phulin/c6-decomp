#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerReligiousTourismReduction final : public GameEffects::Effects::PlayerEffect {
    int m_iModifier;
public:
    // XP2 declaration 0x234ff70
    static const char * GetTypeName();
    // XP2 declaration 0x234ff80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234ff90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2350010
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2350030
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
