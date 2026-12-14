#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TargetTypeCollectionBuilder {
public:
    // XP2 declaration 0x2219420
    static GameCore::Definition::TargetType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
