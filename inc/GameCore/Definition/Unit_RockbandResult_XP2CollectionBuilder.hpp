#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_RockbandResult_XP2; }

namespace GameCore::Definition {

class Unit_RockbandResult_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221e7b0
    static GameCore::Definition::Unit_RockbandResult_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e940
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e950
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
