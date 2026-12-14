#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DeforestationEffectCollectionBuilder {
public:
    // XP2 declaration 0x21f1fc0
    static GameCore::Definition::DeforestationEffect * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f20c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f20d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
