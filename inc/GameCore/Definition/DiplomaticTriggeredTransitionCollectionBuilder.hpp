#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticTriggeredTransition; }

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionCollectionBuilder {
public:
    // XP2 declaration 0x21f3d70
    static GameCore::Definition::DiplomaticTriggeredTransition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3e50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3e60
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
