#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BuildingPrereq; }

namespace GameCore::Definition {

class BuildingPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21ed840
    static GameCore::Definition::BuildingPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed8e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed8f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
