#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class BarbarianTribeNameCollectionBuilder {
public:
    // XP2 declaration 0x21ea2b0
    static GameCore::Definition::BarbarianTribeName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
