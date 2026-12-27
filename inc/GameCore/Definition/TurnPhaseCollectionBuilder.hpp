#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TurnPhase; }

namespace GameCore::Definition {

class TurnPhaseCollectionBuilder {
public:
    // XP2 declaration 0x221a820
    static GameCore::Definition::TurnPhase * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a9b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a9c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
