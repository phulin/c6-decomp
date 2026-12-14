#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidBuildUnitCollectionBuilder {
public:
    // XP2 declaration 0x22007c0
    static GameCore::Definition::Improvement_ValidBuildUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22008a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22008b0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
