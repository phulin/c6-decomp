#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedOceanCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203fb0
    static GameCore::Definition::NamedOceanCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
