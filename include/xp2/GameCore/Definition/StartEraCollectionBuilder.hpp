#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartEraCollectionBuilder {
public:
    // XP2 declaration 0x2218100
    static GameCore::Definition::StartEra * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22183c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22183d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
