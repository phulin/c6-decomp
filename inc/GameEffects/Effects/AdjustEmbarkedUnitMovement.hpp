#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustEmbarkedUnitMovement final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x234b4e0
    static const char * GetTypeName();
    // XP2 declaration 0x234b4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234b500
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234b580
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234b5a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
