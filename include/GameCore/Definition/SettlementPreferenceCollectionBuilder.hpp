#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class SettlementPreferenceCollectionBuilder {
public:
    // XP2 declaration 0x2217b40
    static GameCore::Definition::SettlementPreference * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
