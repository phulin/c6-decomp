#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class StartBiasResourceCollectionBuilder {
public:
    // XP2 declaration 0x2217da0
    static GameCore::Definition::StartBiasResource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217e60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217e70
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
