#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Resource_HarvestCollectionBuilder {
public:
    // XP2 declaration 0x2215e80
    static GameCore::Definition::Resource_Harvest * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215f90
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
