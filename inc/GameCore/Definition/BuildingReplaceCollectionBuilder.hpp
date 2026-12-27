#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BuildingReplace; }

namespace GameCore::Definition {

class BuildingReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21ed980
    static GameCore::Definition::BuildingReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eda20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eda30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
