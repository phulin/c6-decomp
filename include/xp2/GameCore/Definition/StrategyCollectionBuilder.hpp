#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StrategyCollectionBuilder {
public:
    // XP2 declaration 0x2218c60
    static GameCore::Definition::Strategy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218d50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218d60
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
