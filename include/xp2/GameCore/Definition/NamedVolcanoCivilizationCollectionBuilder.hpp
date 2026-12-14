#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class NamedVolcanoCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22046a0
    static GameCore::Definition::NamedVolcanoCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204750
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
