#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantBoostWithGreatPerson final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
    bool m_bTechBoost;
    bool m_bOtherPlayers;
public:
    // XP2 declaration 0x23adf90
    static const char * GetTypeName();
    // XP2 declaration 0x23adfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23adfb0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ae080
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23ae0b0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
