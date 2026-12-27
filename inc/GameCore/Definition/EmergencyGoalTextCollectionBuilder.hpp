#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyGoalText; }

namespace GameCore::Definition {

class EmergencyGoalTextCollectionBuilder {
public:
    // XP2 declaration 0x21f6a20
    static GameCore::Definition::EmergencyGoalText * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6c20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6c30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
