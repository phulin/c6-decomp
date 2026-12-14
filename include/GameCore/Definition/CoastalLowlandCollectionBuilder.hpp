#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CoastalLowlandCollectionBuilder {
public:
    // XP2 declaration 0x21f0370
    static GameCore::Definition::CoastalLowland * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
