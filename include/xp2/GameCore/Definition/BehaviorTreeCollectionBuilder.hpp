#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x21eaf30
    static GameCore::Definition::BehaviorTree * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eafb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eafc0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
