#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Project_YieldConversionCollectionBuilder {
public:
    // XP2 declaration 0x2207440
    static GameCore::Definition::Project_YieldConversion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
