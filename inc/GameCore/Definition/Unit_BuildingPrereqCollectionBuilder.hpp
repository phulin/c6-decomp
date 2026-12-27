#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_BuildingPrereq; }

namespace GameCore::Definition {

class Unit_BuildingPrereqCollectionBuilder {
public:
    // XP2 declaration 0x221e3b0
    static GameCore::Definition::Unit_BuildingPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e470
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e480
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
