#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Building_CitizenYieldChangeCollectionBuilder {
public:
    static GameCore::Definition::Building_CitizenYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
