#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerDeclaredWar : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b9420
    static const char * GetTypeName();
    // XP2 declaration 0x23b9430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b9730
    // XP2 declaration 0x23b97b0
    virtual ~PlayerDeclaredWar();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0x98
    GameCore::PlayerTypes m_localPlayerWatch;  // 0xa8
    GameCore::WarTypes m_neededWarType;  // 0xac
    bool m_mustHaveMet;  // 0xb0
    bool m_excludeJointEmergencies;  // 0xb1
};

} // namespace xp2::GameEffects::Requirements
