#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingBuilding; }

namespace GameCore::Definition {

class StartingBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2218840
    static GameCore::Definition::StartingBuilding * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218980
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218990
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
