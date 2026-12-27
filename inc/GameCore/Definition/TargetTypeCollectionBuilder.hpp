#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TargetType; }

namespace GameCore::Definition {

class TargetTypeCollectionBuilder {
public:
    // XP2 declaration 0x2219420
    static GameCore::Definition::TargetType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22194a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22194b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
