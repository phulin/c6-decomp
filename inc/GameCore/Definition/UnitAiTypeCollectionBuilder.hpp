#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAiType; }

namespace GameCore::Definition {

class UnitAiTypeCollectionBuilder {
public:
    // XP2 declaration 0x221c680
    static GameCore::Definition::UnitAiType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c7d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c7e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
