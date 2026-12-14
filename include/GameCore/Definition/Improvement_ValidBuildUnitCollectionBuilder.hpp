#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Improvement_ValidBuildUnitCollectionBuilder {
public:
    static GameCore::Definition::Improvement_ValidBuildUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
