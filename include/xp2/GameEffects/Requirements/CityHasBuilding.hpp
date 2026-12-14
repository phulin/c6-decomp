#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasBuilding : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23753d0
    static const char * GetTypeName();
    // XP2 declaration 0x23753e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2375620
    // XP2 declaration 0x23756d0
    virtual ~CityHasBuilding();
private:
    GameCore::BuildingTypes m_BuildingType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingPillagedHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
