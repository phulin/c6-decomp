#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Feature_FloodplainCollectionBuilder {
public:
    // XP2 declaration 0x21f9390
    static GameCore::Definition::Feature_Floodplain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9410
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9420
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
