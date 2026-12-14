#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Feature_FloodplainCollectionBuilder {
public:
    // XP2 declaration 0x21f9390
    static GameCore::Definition::Feature_Floodplain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
