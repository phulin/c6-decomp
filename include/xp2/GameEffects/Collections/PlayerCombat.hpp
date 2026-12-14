#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerCombat : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2341330
    // XP2 declaration 0x2341390
    virtual ~PlayerCombat();
    // XP2 declaration 0x23413c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2462890
    PlayerCombat();
private:
    GameEffects::CombatProposals * m_CombatProposals;  // 0x58
    GameCore::PlayerTypes m_PlayerId;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_CombatProposalAdded;  // 0x68
};

} // namespace xp2::GameEffects::Collections
