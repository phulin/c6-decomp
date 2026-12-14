#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticStartStateCollectionBuilder {
public:
    static GameCore::Definition::DiplomaticStartState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
