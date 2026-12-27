#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_YieldChangeBonusWithPower; }

namespace GameCore::Definition {

class Building_YieldChangeBonusWithPowerCollectionBuilder {
public:
    // XP2 declaration 0x21ee800
    static GameCore::Definition::Building_YieldChangeBonusWithPower * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee8c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee8d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
