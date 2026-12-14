#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class EmergencyGoalTextCollectionBuilder {
public:
    // XP2 declaration 0x21f6a20
    static GameCore::Definition::EmergencyGoalText * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
