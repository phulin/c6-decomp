#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StrategyCollectionBuilder {
public:
    // XP2 declaration 0x2218c60
    static GameCore::Definition::Strategy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
