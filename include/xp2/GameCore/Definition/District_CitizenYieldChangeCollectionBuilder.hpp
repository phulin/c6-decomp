#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class District_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f5830
    static GameCore::Definition::District_CitizenYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f58f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5900
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
