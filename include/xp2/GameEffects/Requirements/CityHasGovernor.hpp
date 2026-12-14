#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasGovernor : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b1140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b1360
    // XP2 declaration 0x23b1410
    virtual ~CityHasGovernor();
private:
    bool m_Established;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorEstablished;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorAssigned;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorRemoved;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
