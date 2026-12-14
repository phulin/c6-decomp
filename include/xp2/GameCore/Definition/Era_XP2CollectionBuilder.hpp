#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Era_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f8150
    static GameCore::Definition::Era_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f82d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f82e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
