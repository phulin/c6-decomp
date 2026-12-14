#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class StartBiasResourceCollectionBuilder {
public:
    // XP2 declaration 0x2217da0
    static GameCore::Definition::StartBiasResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
