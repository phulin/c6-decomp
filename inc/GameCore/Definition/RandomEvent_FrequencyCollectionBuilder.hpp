#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Frequency; }

namespace GameCore::Definition {

class RandomEvent_FrequencyCollectionBuilder {
public:
    // XP2 declaration 0x22092b0
    static GameCore::Definition::RandomEvent_Frequency * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209370
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209380
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
