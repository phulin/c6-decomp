#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitOnHomeContinent : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2398270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2398350
    // XP2 declaration 0x23983b0
    virtual ~UnitOnHomeContinent();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
