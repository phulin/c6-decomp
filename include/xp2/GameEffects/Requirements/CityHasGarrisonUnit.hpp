#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasGarrisonUnit : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b0cd0
    static const char * GetTypeName();
    // XP2 declaration 0x23b0ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b0e50
    // XP2 declaration 0x23b0eb0
    virtual ~CityHasGarrisonUnit();
private:
    GameCore::MilitaryFormationTypes m_MilitaryFormation;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
    GameCore::Unit::Instance * pMovedUnit;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
