#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticTriggers_RequiredState; }

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3ef0
    static GameCore::Definition::DiplomaticTriggers_RequiredState * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3f90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3fa0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
