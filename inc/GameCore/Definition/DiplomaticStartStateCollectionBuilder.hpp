#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticStartState; }

namespace GameCore::Definition {

class DiplomaticStartStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3310
    static GameCore::Definition::DiplomaticStartState * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f33d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f33e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
