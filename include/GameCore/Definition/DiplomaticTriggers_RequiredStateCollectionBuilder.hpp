#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredStateCollectionBuilder {
public:
    static GameCore::Definition::DiplomaticTriggers_RequiredState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
