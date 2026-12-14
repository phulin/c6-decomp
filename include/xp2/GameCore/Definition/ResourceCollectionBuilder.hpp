#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ResourceCollectionBuilder {
public:
    // XP2 declaration 0x22152e0
    static GameCore::Definition::Resource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215530
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
