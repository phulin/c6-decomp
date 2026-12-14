#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class GameSpeed_DurationCollectionBuilder {
public:
    // XP2 declaration 0x21f9d40
    static GameCore::Definition::GameSpeed_Duration * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9e10
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
