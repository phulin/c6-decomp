#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasXSpecialtyDistricts : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b2ac0
    static const char * GetTypeName();
    // XP2 declaration 0x23b2ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2e60
    // XP2 declaration 0x23b2f30
    virtual ~CityHasXSpecialtyDistricts();
private:
    int m_Amount;  // 0x88
    bool m_bMustBeFunctioning;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictPillagedHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictRepairedHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
