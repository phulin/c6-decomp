#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GovernorPromotionConditionCollectionBuilder {
public:
    // XP2 declaration 0x21fbbc0
    static GameCore::Definition::GovernorPromotionCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
