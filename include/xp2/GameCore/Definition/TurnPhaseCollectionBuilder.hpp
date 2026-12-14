#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class TurnPhaseCollectionBuilder {
public:
    // XP2 declaration 0x221a820
    static GameCore::Definition::TurnPhase * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a9b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a9c0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
