#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasBuildingTier : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f1d00
    static const char * GetTypeName();
    // XP2 declaration 0x23f1d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f1ef0
    // XP2 declaration 0x23f1f70
    virtual ~CityHasBuildingTier();
private:
    uint32_t m_BuildingTier;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyedHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
