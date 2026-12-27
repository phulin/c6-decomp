#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MutuallyExclusiveBuilding; }

namespace GameCore::Definition {

class MutuallyExclusiveBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2203540
    static GameCore::Definition::MutuallyExclusiveBuilding * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22035e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22035f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
