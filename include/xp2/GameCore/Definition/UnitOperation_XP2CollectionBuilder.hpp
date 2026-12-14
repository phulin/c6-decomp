#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitOperation_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221d860
    static GameCore::Definition::UnitOperation_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221d920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221d930
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
