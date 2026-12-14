#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerCanEverEarnGreatPersonClass : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b8230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b8350
    // XP2 declaration 0x23b83b0
    virtual ~PlayerCanEverEarnGreatPersonClass();
private:
    GameCore::GreatPersonClassTypes m_GreatPersonClass;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGreatPersonCreated;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
