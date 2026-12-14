#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class VictoryCollectionBuilder {
public:
    // XP2 declaration 0x221ed70
    static GameCore::Definition::Victory * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ef90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221efa0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
