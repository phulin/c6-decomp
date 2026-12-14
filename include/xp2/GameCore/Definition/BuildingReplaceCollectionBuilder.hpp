#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BuildingReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21ed980
    static GameCore::Definition::BuildingReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eda20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eda30
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
