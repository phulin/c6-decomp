#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerMajorityReligionIsOwner : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23873e0
    static const char * GetTypeName();
    // XP2 declaration 0x23873f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23874b0
    // XP2 declaration 0x2387510
    virtual ~PlayerMajorityReligionIsOwner();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesReligionEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
