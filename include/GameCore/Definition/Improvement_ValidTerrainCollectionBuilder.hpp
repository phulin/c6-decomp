#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Improvement_ValidTerrainCollectionBuilder {
public:
    static GameCore::Definition::Improvement_ValidTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
