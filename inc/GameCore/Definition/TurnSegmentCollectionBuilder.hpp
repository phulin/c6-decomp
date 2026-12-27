#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TurnSegment; }

namespace GameCore::Definition {

class TurnSegmentCollectionBuilder {
public:
    // XP2 declaration 0x221aad0
    static GameCore::Definition::TurnSegment * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221ac80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221ac90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
