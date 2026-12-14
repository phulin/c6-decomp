#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomEvent_FrequencyCollectionBuilder {
public:
    // XP2 declaration 0x22092b0
    static GameCore::Definition::RandomEvent_Frequency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
