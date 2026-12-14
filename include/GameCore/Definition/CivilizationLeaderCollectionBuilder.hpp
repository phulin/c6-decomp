#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CivilizationLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21efe30
    static GameCore::Definition::CivilizationLeader * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
