#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_UnitMovement; }

namespace GameCore::Definition {

class Feature_UnitMovementCollectionBuilder {
public:
    // XP2 declaration 0x21f95b0
    static GameCore::Definition::Feature_UnitMovement * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9670
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9680
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
