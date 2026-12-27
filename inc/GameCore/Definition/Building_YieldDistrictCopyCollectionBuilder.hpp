#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_YieldDistrictCopy; }

namespace GameCore::Definition {

class Building_YieldDistrictCopyCollectionBuilder {
public:
    // XP2 declaration 0x21ee950
    static GameCore::Definition::Building_YieldDistrictCopy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eea10
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eea20
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
