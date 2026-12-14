#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CivilizationLevel : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2377b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435020
    virtual ~CivilizationLevel();
    // XP2 declaration 0x2506140
    CivilizationLevel();
private:
    int m_OwnerCivLevelHash;  // 0x88
    int m_OpponentCivLevelHash;  // 0x8c
};

} // namespace xp2::GameEffects::Requirements
