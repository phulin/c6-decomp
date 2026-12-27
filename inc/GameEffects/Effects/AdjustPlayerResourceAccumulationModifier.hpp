#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerResourceAccumulationModifier final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_eResourceType;
    int m_iDelta;
public:
    // XP2 declaration 0x23d42f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d4300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d43a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d4460
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d4540
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
