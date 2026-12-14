#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class EmergencyAllianceCollectionBuilder {
public:
    // XP2 declaration 0x21f5f70
    static GameCore::Definition::EmergencyAlliance * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6210
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6220
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
