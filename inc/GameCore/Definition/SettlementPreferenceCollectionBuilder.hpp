#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class SettlementPreference; }

namespace GameCore::Definition {

class SettlementPreferenceCollectionBuilder {
public:
    // XP2 declaration 0x2217b40
    static GameCore::Definition::SettlementPreference * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217be0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217bf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
