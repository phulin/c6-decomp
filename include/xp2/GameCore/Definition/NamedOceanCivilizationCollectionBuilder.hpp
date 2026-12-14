#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class NamedOceanCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203fb0
    static GameCore::Definition::NamedOceanCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204060
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
