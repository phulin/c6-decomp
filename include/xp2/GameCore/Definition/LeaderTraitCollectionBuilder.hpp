#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class LeaderTraitCollectionBuilder {
public:
    // XP2 declaration 0x22016f0
    static GameCore::Definition::LeaderTrait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201790
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22017a0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
