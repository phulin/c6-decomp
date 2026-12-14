#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class District_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f5830
    static GameCore::Definition::District_CitizenYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
