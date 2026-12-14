#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class UnitCommandCollectionBuilder {
public:
    static GameCore::Definition::UnitCommand * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
