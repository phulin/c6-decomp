#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggeredTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f3d70
    static GameCore::Definition::DiplomaticTriggeredTransition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3e50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3e60
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
