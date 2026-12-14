#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerCityStateProtector : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237c360
    static const char * GetTypeName();
    // XP2 declaration 0x237c370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237c560
    // XP2 declaration 0x237c5c0
    virtual ~PlayerCityStateProtector();
private:
    int m_iLowerBound;  // 0x88
    int m_iUpperBound;  // 0x8c
    bool m_bNoLowerBound;  // 0x90
    bool m_bNoUpperBound;  // 0x91
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnStartedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
