#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_TradeRouteYield; }

namespace GameCore::Definition {

class Resource_TradeRouteYieldCollectionBuilder {
public:
    // XP2 declaration 0x2216540
    static GameCore::Definition::Resource_TradeRouteYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216600
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216610
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
