#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Unit_RockbandResult_XP2CollectionBuilder {
public:
    static GameCore::Definition::Unit_RockbandResult_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
