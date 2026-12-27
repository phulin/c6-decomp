#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DistrictReplace; }

namespace GameCore::Definition {

class DistrictReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21f5380
    static GameCore::Definition::DistrictReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5420
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5430
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
