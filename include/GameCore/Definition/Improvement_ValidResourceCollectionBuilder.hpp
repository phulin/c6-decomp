#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_ValidResourceCollectionBuilder {
public:
    static GameCore::Definition::Improvement_ValidResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
