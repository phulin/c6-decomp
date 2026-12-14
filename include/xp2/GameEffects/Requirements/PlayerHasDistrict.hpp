#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasDistrict : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bcd50
    static const char * GetTypeName();
    // XP2 declaration 0x23bcd60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bce80
    // XP2 declaration 0x23bcee0
    virtual ~PlayerHasDistrict();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructedHandle;  // 0x88
    GameCore::DistrictTypes m_eDistrict;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
