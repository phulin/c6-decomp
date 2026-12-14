#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class District_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21f55b0
    static GameCore::Definition::District_BuildChargeProduction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5670
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5680
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
