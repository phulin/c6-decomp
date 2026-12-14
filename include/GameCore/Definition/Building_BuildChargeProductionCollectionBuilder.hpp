#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21edaa0
    static GameCore::Definition::Building_BuildChargeProduction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
