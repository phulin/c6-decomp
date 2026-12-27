#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_BuildChargeProduction; }

namespace GameCore::Definition {

class Building_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21edaa0
    static GameCore::Definition::Building_BuildChargeProduction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21edb60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21edb70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
