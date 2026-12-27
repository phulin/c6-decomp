#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAiInfo; }

namespace GameCore::Definition {

class UnitAiInfoCollectionBuilder {
public:
    // XP2 declaration 0x221c580
    static GameCore::Definition::UnitAiInfo * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c630
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
