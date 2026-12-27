#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitUpgrade; }

namespace GameCore::Definition {

class UnitUpgradeCollectionBuilder {
public:
    // XP2 declaration 0x221e2b0
    static GameCore::Definition::UnitUpgrade * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e350
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e360
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
