#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21edc00
    static GameCore::Definition::Building_CitizenYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
