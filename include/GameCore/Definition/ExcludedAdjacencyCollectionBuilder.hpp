#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ExcludedAdjacencyCollectionBuilder {
public:
    // XP2 declaration 0x21f8330
    static GameCore::Definition::ExcludedAdjacency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
