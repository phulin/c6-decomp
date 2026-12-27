#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_RebellionTag; }

namespace GameCore::Definition {

class Unit_RebellionTagCollectionBuilder {
public:
    // XP2 declaration 0x221e610
    static GameCore::Definition::Unit_RebellionTag * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e710
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e720
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
