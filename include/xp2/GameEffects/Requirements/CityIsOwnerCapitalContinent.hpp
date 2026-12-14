#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityIsOwnerCapitalContinent : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2377270
    static const char * GetTypeName();
    // XP2 declaration 0x2377280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2377360
    // XP2 declaration 0x23773c0
    virtual ~CityIsOwnerCapitalContinent();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCapitalChangedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
