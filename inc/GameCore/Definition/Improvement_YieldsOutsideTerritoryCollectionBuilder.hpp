#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_YieldsOutsideTerritory; }

namespace GameCore::Definition {

class Improvement_YieldsOutsideTerritoryCollectionBuilder {
public:
    // XP2 declaration 0x22011d0
    static GameCore::Definition::Improvement_YieldsOutsideTerritory * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201260
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
