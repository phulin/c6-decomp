#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DeforestationLevelCollectionBuilder {
public:
    // XP2 declaration 0x21f2160
    static GameCore::Definition::DeforestationLevel * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
