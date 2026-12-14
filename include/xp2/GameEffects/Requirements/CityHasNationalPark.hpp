#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasNationalPark : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2376590
    static const char * GetTypeName();
    // XP2 declaration 0x23765a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2376660
    // XP2 declaration 0x23766c0
    virtual ~CityHasNationalPark();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnNationalParkBuiltHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
