#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f3d70
    static GameCore::Definition::DiplomaticTriggeredTransition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
