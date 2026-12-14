#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class TurnTimerCollectionBuilder {
public:
    // XP2 declaration 0x221ad20
    static GameCore::Definition::TurnTimer * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ade0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221adf0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
