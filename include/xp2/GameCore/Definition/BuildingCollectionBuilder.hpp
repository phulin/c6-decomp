#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BuildingCollectionBuilder {
public:
    // XP2 declaration 0x21ecd30
    static GameCore::Definition::Building * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed550
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
