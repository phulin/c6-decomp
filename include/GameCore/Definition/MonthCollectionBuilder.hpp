#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MonthCollectionBuilder {
public:
    static GameCore::Definition::Month * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
