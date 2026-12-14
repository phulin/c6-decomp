#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerNotCompetingMinors : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c1700
    static const char * GetTypeName();
    // XP2 declaration 0x23c1710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c17d0
    // XP2 declaration 0x23c1830
    virtual ~PlayerNotCompetingMinors();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceToken;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
