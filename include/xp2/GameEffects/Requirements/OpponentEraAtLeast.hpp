#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpponentEraAtLeast : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23b65d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24370b0
    virtual ~OpponentEraAtLeast();
    // XP2 declaration 0x25b5f40
    OpponentEraAtLeast();
private:
    GameCore::EraTypes m_MinimumEra;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
