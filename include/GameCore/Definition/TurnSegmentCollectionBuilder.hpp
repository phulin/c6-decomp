#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TurnSegmentCollectionBuilder {
public:
    // XP2 declaration 0x221aad0
    static GameCore::Definition::TurnSegment * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
