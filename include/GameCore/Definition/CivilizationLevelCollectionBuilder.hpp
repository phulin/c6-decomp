#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CivilizationLevelCollectionBuilder {
public:
    // XP2 declaration 0x21eff50
    static GameCore::Definition::CivilizationLevel * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0100
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0110
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
