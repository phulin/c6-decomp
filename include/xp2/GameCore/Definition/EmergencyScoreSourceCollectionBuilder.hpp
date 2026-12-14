#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class EmergencyScoreSourceCollectionBuilder {
public:
    // XP2 declaration 0x21f71c0
    static GameCore::Definition::EmergencyScoreSource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f7550
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f7560
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
