#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerCompetingMinors : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b8c20
    static const char * GetTypeName();
    // XP2 declaration 0x23b8c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b8d70
    // XP2 declaration 0x23b8dd0
    virtual ~PlayerCompetingMinors();
private:
    int m_PercentCompeting;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceToken;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
