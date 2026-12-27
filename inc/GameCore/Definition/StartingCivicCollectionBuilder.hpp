#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingCivic; }

namespace GameCore::Definition {

class StartingCivicCollectionBuilder {
public:
    // XP2 declaration 0x22189e0
    static GameCore::Definition::StartingCivic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218a80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218a90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
