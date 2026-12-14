#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GovernmentBonusNameCollectionBuilder {
public:
    // XP2 declaration 0x21fae90
    static GameCore::Definition::GovernmentBonusName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
