#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class TriggeredBehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x221a5a0
    static GameCore::Definition::TriggeredBehaviorTree * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a6c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a6d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
