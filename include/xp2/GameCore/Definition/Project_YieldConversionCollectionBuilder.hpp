#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Project_YieldConversionCollectionBuilder {
public:
    // XP2 declaration 0x2207440
    static GameCore::Definition::Project_YieldConversion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207500
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207510
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
