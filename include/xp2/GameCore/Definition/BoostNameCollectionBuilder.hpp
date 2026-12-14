#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BoostNameCollectionBuilder {
public:
    // XP2 declaration 0x21ec5b0
    static GameCore::Definition::BoostName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ec650
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ec660
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
