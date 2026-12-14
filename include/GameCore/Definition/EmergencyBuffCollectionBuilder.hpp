#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class EmergencyBuffCollectionBuilder {
public:
    // XP2 declaration 0x21f6690
    static GameCore::Definition::EmergencyBuff * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
