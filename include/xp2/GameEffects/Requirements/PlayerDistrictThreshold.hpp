#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerDistrictThreshold : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b9b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ba390
    // XP2 declaration 0x23ba460
    virtual ~PlayerDistrictThreshold();
private:
    int m_iDistrictPercentThreshold;  // 0x88
    int m_iMinNumberDistricts;  // 0x8c
    bool m_bAboveThreshold;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuilt;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyed;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityPopulationChanged;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructed;  // 0xc8
};

} // namespace xp2::GameEffects::Requirements
