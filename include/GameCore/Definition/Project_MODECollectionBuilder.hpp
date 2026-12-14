#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Project_MODECollectionBuilder {
public:
    static GameCore::Definition::Project_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
