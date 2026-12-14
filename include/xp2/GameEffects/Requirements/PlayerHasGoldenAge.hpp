#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasGoldenAge : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bd540
    static const char * GetTypeName();
    // XP2 declaration 0x23bd550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bd610
    // XP2 declaration 0x23bd670
    virtual ~PlayerHasGoldenAge();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGoldenAgeChanged;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
