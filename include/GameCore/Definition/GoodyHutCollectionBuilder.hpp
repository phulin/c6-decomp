#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class GoodyHutCollectionBuilder {
public:
    // XP2 declaration 0x21fa140
    static GameCore::Definition::GoodyHut * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
