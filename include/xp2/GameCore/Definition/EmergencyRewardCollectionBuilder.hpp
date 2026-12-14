#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class EmergencyRewardCollectionBuilder {
public:
    // XP2 declaration 0x21f6d20
    static GameCore::Definition::EmergencyReward * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6e80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6e90
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
