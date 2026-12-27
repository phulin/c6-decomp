#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorPromotionCondition; }

namespace GameCore::Definition {

class GovernorPromotionConditionCollectionBuilder {
public:
    // XP2 declaration 0x21fbbc0
    static GameCore::Definition::GovernorPromotionCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbcb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
