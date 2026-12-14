#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class District_TradeRouteYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f5ab0
    static GameCore::Definition::District_TradeRouteYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
