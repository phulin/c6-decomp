#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TriggeredBehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x221a5a0
    static GameCore::Definition::TriggeredBehaviorTree * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
