#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GoodyHutSubType_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fa5a0
    static GameCore::Definition::GoodyHutSubType_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
