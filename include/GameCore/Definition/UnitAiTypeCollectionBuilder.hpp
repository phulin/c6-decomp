#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class UnitAiTypeCollectionBuilder {
public:
    // XP2 declaration 0x221c680
    static GameCore::Definition::UnitAiType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
