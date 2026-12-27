#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedLakeCivilization; }

namespace GameCore::Definition {

class NamedLakeCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203b10
    static GameCore::Definition::NamedLakeCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203bb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203bc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
