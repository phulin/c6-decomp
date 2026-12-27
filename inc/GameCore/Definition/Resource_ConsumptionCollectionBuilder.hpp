#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Consumption; }

namespace GameCore::Definition {

class Resource_ConsumptionCollectionBuilder {
public:
    // XP2 declaration 0x2215b20
    static GameCore::Definition::Resource_Consumption * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215c90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215ca0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
