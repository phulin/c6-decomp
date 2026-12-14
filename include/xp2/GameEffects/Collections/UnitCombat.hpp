#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class UnitCombat : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2343340
    // XP2 declaration 0x23433a0
    virtual ~UnitCombat();
    // XP2 declaration 0x23433d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameEffects::CombatProposals * m_CombatProposals;  // 0x58
    xp2::Type<"GameCore::Player::UnitID"> m_UnitId;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_CombatProposalAdded;  // 0x68
};

} // namespace xp2::GameEffects::Collections
