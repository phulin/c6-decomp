#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllianceCombats : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2399710
    // XP2 declaration 0x2399780
    virtual ~AllianceCombats();
    // XP2 declaration 0x23997b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25626c0
    AllianceCombats();
private:
    GameEffects::CombatProposals * m_CombatProposals;  // 0x58
    GameCore::PlayerTypes m_PlayerA;  // 0x60
    GameCore::PlayerTypes m_PlayerB;  // 0x64
    xp2::Type<"GameCore::Message::Handle"> m_CombatProposalAdded;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_CombatProposalRemoved;  // 0x78
};

} // namespace xp2::GameEffects::Collections
