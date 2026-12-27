#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerMaxWarmongerPercent final : public GameEffects::Effects::PlayerEffect {
    int m_MaxPercent;
public:
    // XP2 declaration 0x234f420
    static const char * GetTypeName();
    // XP2 declaration 0x234f430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234f440
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234f4c0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234f4e0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
