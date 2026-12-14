#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BarbarianTribe_MapConditionCollectionBuilder {
public:
    static GameCore::Definition::BarbarianTribe_MapCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
