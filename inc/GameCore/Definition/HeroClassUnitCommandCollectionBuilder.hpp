#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClassUnitCommand; }

namespace GameCore::Definition {

class HeroClassUnitCommandCollectionBuilder {
public:
    // XP2 declaration 0x21fef10
    static GameCore::Definition::HeroClassUnitCommand * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ff020
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ff030
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
