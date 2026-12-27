#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticTrigger; }

namespace GameCore::Definition {

class DiplomaticTriggerCollectionBuilder {
public:
    // XP2 declaration 0x21f3c40
    static GameCore::Definition::DiplomaticTrigger * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3cc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3cd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
