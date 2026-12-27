#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BehaviorTree; }

namespace GameCore::Definition {

class BehaviorTreeCollectionBuilder {
public:
    // XP2 declaration 0x21eaf30
    static GameCore::Definition::BehaviorTree * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eafb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eafc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
