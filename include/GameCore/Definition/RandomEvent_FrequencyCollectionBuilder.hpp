#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class RandomEvent_FrequencyCollectionBuilder {
public:
    static GameCore::Definition::RandomEvent_Frequency * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
