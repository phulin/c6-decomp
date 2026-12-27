#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedOceanCivilization; }

namespace GameCore::Definition {

class NamedOceanCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203fb0
    static GameCore::Definition::NamedOceanCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204060
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
