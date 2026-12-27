#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_TradeRouteYield; }

namespace GameCore::Definition {

class District_TradeRouteYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f5ab0
    static GameCore::Definition::District_TradeRouteYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5ba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5bb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
