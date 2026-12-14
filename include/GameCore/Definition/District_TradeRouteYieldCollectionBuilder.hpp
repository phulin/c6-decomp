#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class District_TradeRouteYieldCollectionBuilder {
public:
    static GameCore::Definition::District_TradeRouteYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
