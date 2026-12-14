#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasDistrict : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b0340
    static const char * GetTypeName();
    // XP2 declaration 0x23b0350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b0720
    // XP2 declaration 0x23b07f0
    virtual ~CityHasDistrict();
private:
    GameCore::DistrictTypes m_DistrictType;  // 0x88
    bool m_bExactMatch;  // 0x8c
    bool m_bMustBeFunctioning;  // 0x8d
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictBuiltHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictPillagedHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictRepairedHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
