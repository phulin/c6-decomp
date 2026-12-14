#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasGovernorWithXTitles : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b1650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b18e0
    // XP2 declaration 0x23b1990
    virtual ~CityHasGovernorWithXTitles();
private:
    bool m_Established;  // 0x88
    int m_Amount;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorEstablished;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorRemoved;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorPromoted;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
