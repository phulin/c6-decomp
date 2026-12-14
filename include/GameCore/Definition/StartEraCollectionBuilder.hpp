#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartEraCollectionBuilder {
public:
    // XP2 declaration 0x2218100
    static GameCore::Definition::StartEra * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
