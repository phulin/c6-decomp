#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasBuilding : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bc590
    static const char * GetTypeName();
    // XP2 declaration 0x23bc5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bc6c0
    // XP2 declaration 0x23bc720
    virtual ~PlayerHasBuilding();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0x88
    GameCore::BuildingTypes m_eBuilding;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
