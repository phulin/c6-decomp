#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasMet : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2383580
    static const char * GetTypeName();
    // XP2 declaration 0x2383590
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2383650
    // XP2 declaration 0x23836b0
    virtual ~PlayerHasMet();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnHasMetEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
