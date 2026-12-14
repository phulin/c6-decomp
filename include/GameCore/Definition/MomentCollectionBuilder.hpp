#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MomentCollectionBuilder {
public:
    // XP2 declaration 0x2202c10
    static GameCore::Definition::Moment * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
