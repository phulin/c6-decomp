#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class EmergencyGoalTextCollectionBuilder {
public:
    // XP2 declaration 0x21f6a20
    static GameCore::Definition::EmergencyGoalText * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6c20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6c30
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
