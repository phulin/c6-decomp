#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DeforestationEffect; }

namespace GameCore::Definition {

class DeforestationEffectCollectionBuilder {
public:
    // XP2 declaration 0x21f1fc0
    static GameCore::Definition::DeforestationEffect * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f20c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f20d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
