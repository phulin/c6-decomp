#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class FoundedNoReligion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2379c10
    static const char * GetTypeName();
    // XP2 declaration 0x2379c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2379ce0
    // XP2 declaration 0x2379d40
    virtual ~FoundedNoReligion();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnReligionFoundedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
