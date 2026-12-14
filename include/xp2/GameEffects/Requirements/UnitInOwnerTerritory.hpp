#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitInOwnerTerritory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23975b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397720
    // XP2 declaration 0x23977a0
    virtual ~UnitInOwnerTerritory();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_PlotAnnexedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
