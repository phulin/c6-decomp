#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedRiverCivilization; }

namespace GameCore::Definition {

class NamedRiverCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2204200
    static GameCore::Definition::NamedRiverCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22042a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22042b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
