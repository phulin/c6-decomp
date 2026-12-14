#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MajorStartingUnitCollectionBuilder {
public:
    // XP2 declaration 0x2201c70
    static GameCore::Definition::MajorStartingUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201e10
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
