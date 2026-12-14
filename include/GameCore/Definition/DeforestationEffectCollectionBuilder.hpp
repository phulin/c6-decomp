#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DeforestationEffectCollectionBuilder {
public:
    // XP2 declaration 0x21f1fc0
    static GameCore::Definition::DeforestationEffect * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
