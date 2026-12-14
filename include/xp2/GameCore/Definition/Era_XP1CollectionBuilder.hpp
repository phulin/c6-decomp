#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Era_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f7f80
    static GameCore::Definition::Era_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f80f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8100
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
