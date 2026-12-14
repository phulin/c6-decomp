#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class VictoryCollectionBuilder {
public:
    // XP2 declaration 0x221ed70
    static GameCore::Definition::Victory * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
