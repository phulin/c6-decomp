#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerAlwaysAllowedCommemorationQuest : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b7170
    static const char * GetTypeName();
    // XP2 declaration 0x23b7180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b7240
    // XP2 declaration 0x23b72a0
    virtual ~PlayerAlwaysAllowedCommemorationQuest();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCommemorationBegun;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
