#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3ef0
    static GameCore::Definition::DiplomaticTriggers_RequiredState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
