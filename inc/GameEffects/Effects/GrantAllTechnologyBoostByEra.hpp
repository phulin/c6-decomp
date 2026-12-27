#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EraTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantAllTechnologyBoostByEra final : public GameEffects::Effects::PlayerEffect {
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
public:
    // XP2 declaration 0x2369ac0
    static const char * GetTypeName();
    // XP2 declaration 0x2369ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369ae0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2369b90
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2369bb0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2369bc0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
