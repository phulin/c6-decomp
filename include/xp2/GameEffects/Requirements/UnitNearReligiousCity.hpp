#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitNearReligiousCity : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2397a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397c90
    // XP2 declaration 0x2397d40
    virtual ~UnitNearReligiousCity();
private:
    bool m_bFriendlyCity;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesReligionEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredEventHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
