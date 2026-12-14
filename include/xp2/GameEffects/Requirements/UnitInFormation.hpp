#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitInFormation : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2397390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2397460
    // XP2 declaration 0x23974c0
    virtual ~UnitInFormation();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitFormationChangedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
