#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BarbarianTribeForceCollectionBuilder {
public:
    // XP2 declaration 0x21ea050
    static GameCore::Definition::BarbarianTribeForce * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
