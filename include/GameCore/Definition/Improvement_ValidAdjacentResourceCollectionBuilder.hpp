#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentResourceCollectionBuilder {
public:
    static GameCore::Definition::Improvement_ValidAdjacentResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
