#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Government_SlotCountCollectionBuilder {
public:
    // XP2 declaration 0x21fb1e0
    static GameCore::Definition::Government_SlotCount * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
