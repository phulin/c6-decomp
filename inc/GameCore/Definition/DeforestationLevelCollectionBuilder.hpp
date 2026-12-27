#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DeforestationLevel; }

namespace GameCore::Definition {

class DeforestationLevelCollectionBuilder {
public:
    // XP2 declaration 0x21f2160
    static GameCore::Definition::DeforestationLevel * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2260
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2270
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
