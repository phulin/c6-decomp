#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class SpecificLeaderEliminated : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23917c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23917d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23918e0
    // XP2 declaration 0x2391940
    virtual ~SpecificLeaderEliminated();
private:
    // XP2 declaration 0x2391960
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2391a50
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
    GameCore::LeaderTypes m_eSpecificLeader;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
