#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitEmbarked : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c9c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c9d60
    // XP2 declaration 0x23c9dc0
    virtual ~UnitEmbarked();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
