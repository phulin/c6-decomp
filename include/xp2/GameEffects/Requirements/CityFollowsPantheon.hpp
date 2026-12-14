#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityFollowsPantheon : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2374b40
    static const char * GetTypeName();
    // XP2 declaration 0x2374b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2374c10
    // XP2 declaration 0x2374c70
    virtual ~CityFollowsPantheon();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesPantheonEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
