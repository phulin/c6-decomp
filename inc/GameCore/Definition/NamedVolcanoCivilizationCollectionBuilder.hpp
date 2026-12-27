#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedVolcanoCivilization; }

namespace GameCore::Definition {

class NamedVolcanoCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22046a0
    static GameCore::Definition::NamedVolcanoCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204750
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
