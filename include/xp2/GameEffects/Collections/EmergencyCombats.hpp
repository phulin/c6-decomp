#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class EmergencyCombats : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239c240
    // XP2 declaration 0x239c2b0
    virtual ~EmergencyCombats();
    // XP2 declaration 0x239c2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25683d0
    EmergencyCombats();
private:
    GameEffects::CombatProposals * m_CombatProposals;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_CombatProposalAdded;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_CombatProposalRemoved;  // 0x70
};

} // namespace xp2::GameEffects::Collections
