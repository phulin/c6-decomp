#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasManyAlliances : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23be100
    static const char * GetTypeName();
    // XP2 declaration 0x23be110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23be290
    // XP2 declaration 0x23be2f0
    virtual ~PlayerHasManyAlliances();
private:
    int m_minimumOwnerAlliances;  // 0x88
    bool m_checkForFewer;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnStartHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
