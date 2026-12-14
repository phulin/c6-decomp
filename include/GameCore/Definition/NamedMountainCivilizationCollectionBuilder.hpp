#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedMountainCivilizationCollectionBuilder {
public:
    static GameCore::Definition::NamedMountainCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
