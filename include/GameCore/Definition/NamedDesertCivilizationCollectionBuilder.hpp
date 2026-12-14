#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedDesertCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22038c0
    static GameCore::Definition::NamedDesertCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
