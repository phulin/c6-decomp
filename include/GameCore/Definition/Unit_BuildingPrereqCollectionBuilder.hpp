#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Unit_BuildingPrereqCollectionBuilder {
public:
    static GameCore::Definition::Unit_BuildingPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
