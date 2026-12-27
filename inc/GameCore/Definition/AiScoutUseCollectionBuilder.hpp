#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiScoutUse; }

namespace GameCore::Definition {

class AiScoutUseCollectionBuilder {
public:
    // XP2 declaration 0x21e8d30
    static GameCore::Definition::AiScoutUse * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8db0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8dc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
