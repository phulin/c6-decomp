#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustDiplomaticActionPreference : public GameEffects::Effects::PlayerEffect {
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
    // XP2 declaration 0x2431810
    // XP2 declaration 0x2431840
    virtual ~AdjustDiplomaticActionPreference();
    // XP2 declaration 0x24808b0
    static void Construct();
private:
    bool m_favored;  // 0x8
    xp2::Type<"Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> >"> m_actions;  // 0x10
    GameEffects::PlayerReference m_owner;  // 0x28
};

} // namespace GameEffects::Effects
