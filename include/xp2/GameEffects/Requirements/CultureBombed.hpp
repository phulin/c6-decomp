#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CultureBombed : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2378170
    static const char * GetTypeName();
    // XP2 declaration 0x2378180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2378240
    // XP2 declaration 0x23782a0
    virtual ~CultureBombed();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCultureBombedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
