#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerWallThreshold : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c3830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c4240
    // XP2 declaration 0x23c4330
    virtual ~PlayerWallThreshold();
private:
    float m_fAverageWallLevelThreshold;  // 0x88
    bool m_bAboveThreshold;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuilt;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyed;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructed;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyed;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingPillageChanged;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements
