#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitIsLevied : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f4380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f4450
    // XP2 declaration 0x23f44b0
    virtual ~UnitIsLevied();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitLeviedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
