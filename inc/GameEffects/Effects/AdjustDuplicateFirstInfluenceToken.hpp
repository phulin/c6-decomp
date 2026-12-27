#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustDuplicateFirstInfluenceToken final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x234b200
    static const char * GetTypeName();
    // XP2 declaration 0x234b210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234b220
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234b2a0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234b2e0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
