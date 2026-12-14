#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GreatPersonTypeMatches : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b57a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b58e0
    // XP2 declaration 0x23b5940
    virtual ~GreatPersonTypeMatches();
private:
    GameCore::GreatPersonClassTypes m_eGreatPersonType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGreatPersonCreatedEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
