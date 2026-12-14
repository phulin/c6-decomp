#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartEra_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2218460
    static GameCore::Definition::StartEra_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218530
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
