#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Government_SlotCountCollectionBuilder {
public:
    // XP2 declaration 0x21fb1e0
    static GameCore::Definition::Government_SlotCount * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb2a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb2b0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
