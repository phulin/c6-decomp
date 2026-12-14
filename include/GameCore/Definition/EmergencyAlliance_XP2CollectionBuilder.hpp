#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class EmergencyAlliance_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f63d0
    static GameCore::Definition::EmergencyAlliance_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
