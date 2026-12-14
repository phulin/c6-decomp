#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AiScoutUseCollectionBuilder {
public:
    // XP2 declaration 0x21e8d30
    static GameCore::Definition::AiScoutUse * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
