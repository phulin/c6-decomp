#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Unit_RebellionTagCollectionBuilder {
public:
    // XP2 declaration 0x221e610
    static GameCore::Definition::Unit_RebellionTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e710
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e720
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
