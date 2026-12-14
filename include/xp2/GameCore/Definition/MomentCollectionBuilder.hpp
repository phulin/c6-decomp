#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MomentCollectionBuilder {
public:
    // XP2 declaration 0x2202c10
    static GameCore::Definition::Moment * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202fd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202fe0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
