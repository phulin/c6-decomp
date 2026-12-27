#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedSeaCivilization; }

namespace GameCore::Definition {

class NamedSeaCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2204450
    static GameCore::Definition::NamedSeaCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22044f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204500
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
