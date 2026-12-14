#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class HeroClassUnitCommandCollectionBuilder {
public:
    // XP2 declaration 0x21fef10
    static GameCore::Definition::HeroClassUnitCommand * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ff020
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ff030
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
