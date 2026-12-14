#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GoodyHutCollectionBuilder {
public:
    // XP2 declaration 0x21fa140
    static GameCore::Definition::GoodyHut * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa220
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa230
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
