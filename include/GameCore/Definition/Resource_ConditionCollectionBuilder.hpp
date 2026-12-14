#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Resource_ConditionCollectionBuilder {
public:
    static GameCore::Definition::Resource_Condition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
