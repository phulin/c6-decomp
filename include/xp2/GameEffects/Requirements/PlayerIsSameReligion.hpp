#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSameReligion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bf740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bf800
    // XP2 declaration 0x23bf860
    virtual ~PlayerIsSameReligion();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConvertedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
