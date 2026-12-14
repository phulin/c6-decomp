#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasPantheon : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2384c80
    static const char * GetTypeName();
    // XP2 declaration 0x2384c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2384d70
    // XP2 declaration 0x2384dd0
    virtual ~PlayerHasPantheon();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesPantheonEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
