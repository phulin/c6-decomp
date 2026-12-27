#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameEffects::Effects {

class AdjustDiplomaticActionPreference final : public GameEffects::Effects::PlayerEffect {
    bool m_favored;
    ::Types::Vector<GameCore::AI::DiplomaticActions, ::Types::LinearAlloc::Default<1, 0> > m_actions;
    GameEffects::PlayerReference m_owner;
public:
    // XP2 declaration 0x2349e90
    static const char * GetTypeName();
    // XP2 declaration 0x2349ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349eb0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349fc0
    virtual bool Apply(GameEffects::PlayerReference player);
    // XP2 declaration 0x234a050
    virtual bool Remove(GameEffects::PlayerReference player);
};

} // namespace GameEffects::Effects
