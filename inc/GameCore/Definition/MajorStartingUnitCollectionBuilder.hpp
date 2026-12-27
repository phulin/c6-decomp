#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MajorStartingUnit; }

namespace GameCore::Definition {

class MajorStartingUnitCollectionBuilder {
public:
    // XP2 declaration 0x2201c70
    static GameCore::Definition::MajorStartingUnit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201e10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
