#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustBannedDiplomaticActions final : public GameEffects::Effects::PlayerEffect {
    GameCore::AI::DiplomaticActions m_DiploAction;
    bool m_Banned;
public:
    // XP2 declaration 0x23cde30
    static const char * GetTypeName();
    // XP2 declaration 0x23cde40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cde50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cdef0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cdf30
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
