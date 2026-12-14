#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedVolcanoCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22046a0
    static GameCore::Definition::NamedVolcanoCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
