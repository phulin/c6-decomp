#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class UnitAiTypeCollectionBuilder {
public:
    // XP2 declaration 0x221c680
    static GameCore::Definition::UnitAiType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c7d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c7e0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
