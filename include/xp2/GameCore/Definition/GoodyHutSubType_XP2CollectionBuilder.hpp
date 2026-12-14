#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GoodyHutSubType_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fa5a0
    static GameCore::Definition::GoodyHutSubType_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa670
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
