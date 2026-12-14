#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CongressAiChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f0d10
    static GameCore::Definition::CongressAiChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
