#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentEraAgeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b6230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437090
    virtual ~OpponentEraAgeMatches();
    // XP2 declaration 0x25b5760
    OpponentEraAgeMatches();
private:
    int m_Type;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
